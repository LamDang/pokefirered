#!/usr/bin/env python3
"""Browser-based pixel editor for the Vietnamese game fonts.

Run it, open the printed URL, click (or drag) pixels to toggle them black/white,
then Save. It writes graphics/fonts/vietnamese_<variant>.png directly and
recomputes the advance widths of the cells you edited ("clip right to the
necessary width"), exactly like font_edit_import.py — so it replaces the old
export -> paint-in-MS-Paint -> import round-trip.

Multi-colour special glyphs (palette index 2/3, e.g. the gender symbols) keep
their extra colours: only pixels you click change, and untouched indices are
written back verbatim.

Usage:   python3 tools/loc/font_editor.py [normal male female small ...]
         (defaults to every variant it can find; pass names to limit the list)
Then open http://127.0.0.1:8765/  and pick a variant in the page.
"""
import json
import os
import re
import subprocess
import sys
import unicodedata
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

from PIL import Image

from vi_font_layout import glyph_geom, sheet_xy

MIN_WIDTH = 3      # advance for blank cells (e.g. space)
PORT = 8765

# Blue guide per variant (target advance width, rows the renderer uses). For the
# small font, match the narrow English metrics: keep the red advance line on/before
# the blue line at x=5 (~4px of ink) so glyphs fit the battle UI slots. None = full.
BOUNDS = {"small": (5, 13)}


def font_path(variant):
    return f"graphics/fonts/vietnamese_{variant}.png"


def ref_font_path(variant):
    # English glyph sheet for the same variant: the "standard" to match.
    return f"graphics/fonts/latin_{variant}.png"


def widths_path(variant):
    return f"tools/loc/vi_widths_{variant}.tsv"


def byte_to_char():
    # charmap.txt = base labels; several chars can map to one byte (Latin + a
    # Japanese duplicate). Prefer the non-CJK char so we don't label, say, 0x59
    # as 'ケ'. vi_glyph_layout.tsv is authoritative for the VI font and overrides.
    out = {}
    if os.path.exists("charmap.txt"):
        for line in open("charmap.txt", encoding="utf-8"):
            m = re.match(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
            if m:
                b, c = int(m.group(2), 16), m.group(1)
                cur = out.get(b)
                if cur is None or (ord(cur) >= 0x3000 and ord(c) < 0x3000):
                    out[b] = c
    layout = "tools/loc/vi_glyph_layout.tsv"
    if os.path.exists(layout):
        for line in open(layout, encoding="utf-8"):
            if line.startswith("#") or "\t" not in line:
                continue
            p = line.rstrip("\n").split("\t")
            if len(p) >= 2 and len(p[0]) == 1:
                out[int(p[1], 16)] = p[0]   # VI layout wins
    return out


def load_widths(variant):
    w = {}
    path = widths_path(variant)
    if os.path.exists(path):
        for line in open(path):
            if line.startswith("#") or "\t" not in line:
                continue
            b, val = line.split("\t")
            w[int(b, 16)] = int(val)
    return w


def available_variants(requested):
    if requested:
        return [v for v in requested if os.path.exists(font_path(v))]
    found = []
    for v in ("normal", "male", "female", "small"):
        if os.path.exists(font_path(v)):
            found.append(v)
    return found


def char_to_byte():
    """English charmap: char -> byte (Latin entries only). First mapping wins so
    we keep the Latin byte, not a CJK duplicate."""
    out = {}
    if os.path.exists("charmap.txt"):
        for line in open("charmap.txt", encoding="utf-8"):
            m = re.match(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
            if m:
                ch, b = m.group(1), int(m.group(2), 16)
                if ch not in out and ord(ch) < 0x3000:
                    out[ch] = b
    return out


def base_letter(ch):
    """Strip Vietnamese/French diacritics to the underlying ASCII letter:
    Ý->Y, Ấ->A, ế->e, ơ->o, đ->d, … ('' if there's no plain-letter base)."""
    nfd = unicodedata.normalize("NFD", ch)
    out = "".join(c for c in nfd if not unicodedata.combining(c))
    out = out.replace("đ", "d").replace("Đ", "D")
    return out[:1]


def read_ref(variant):
    """Per-byte English reference, chosen BY CHARACTER (not by byte position, which
    doesn't line up for the Vietnamese-only cells). For each glyph:
      - exact: the English glyph of the same character, if English has it inked;
      - else base: the English glyph of the same letter WITHOUT its accent
        (Ý->Y, ế->e, đ->d) so you get the letter body to add the diacritic to.
    Returns a list of {px, src, exact} or None (no English source) per byte, or
    None entirely if there's no latin_<variant>.png."""
    path = ref_font_path(variant)
    if not os.path.exists(path):
        return None
    im = Image.open(path).convert("P")
    px = im.load()
    gw, gh, n = glyph_geom(variant)
    b2c = byte_to_char()
    c2b = char_to_byte()

    def grid_at(byte):
        g = [[1 if px[sheet_xy(variant, byte, x, y)] == 1 else 0 for x in range(gw)]
             for y in range(gh)]
        return g, any(any(row) for row in g)

    refs = []
    for byte in range(n):
        ch = b2c.get(byte, "")
        chosen = None
        if ch and ch in c2b:                       # exact same character
            g, ink = grid_at(c2b[ch])
            if ink:
                chosen = {"px": g, "src": ch, "exact": True}
        if chosen is None and ch:                  # fall back to base letter
            base = base_letter(ch)
            if base and base in c2b:
                g, ink = grid_at(c2b[base])
                if ink:
                    chosen = {"px": g, "src": base, "exact": False}
        refs.append(chosen)
    return refs


def read_data(variant):
    """Logical glyph bitmaps (decoded from the packed sheet) + labels/widths."""
    im = Image.open(font_path(variant)).convert("P")
    px = im.load()
    gw, gh, n = glyph_geom(variant)
    b2c = byte_to_char()
    widths = load_widths(variant)
    ref = read_ref(variant)
    glyphs = []
    for byte in range(n):
        grid = [[px[sheet_xy(variant, byte, x, y)] for x in range(gw)]
                for y in range(gh)]
        r = ref[byte] if ref else None
        glyphs.append({
            "byte": byte,
            "char": b2c.get(byte, ""),
            "width": widths.get(byte, 0),
            "px": grid,
            "ref": r["px"] if r else None,
            "refSrc": r["src"] if r else "",
            "refExact": r["exact"] if r else False,
        })
    return {
        "variant": variant,
        "glyphW": gw,
        "glyphH": gh,
        "bound": BOUNDS.get(variant),
        "minWidth": MIN_WIDTH,
        "hasRef": ref is not None,
        "glyphs": glyphs,
    }


def save_cells(variant, cells):
    """cells: [{byte, px: gh x gw indices}]. Writes PNG + widths + header."""
    im = Image.open(font_path(variant)).convert("P")
    px = im.load()
    gw, gh, _ = glyph_geom(variant)
    widths = load_widths(variant)
    for cell in cells:
        byte = cell["byte"]
        grid = cell["px"]
        maxx = -1
        for y in range(gh):
            for x in range(gw):
                # WYSIWYG: the editor shows/edits the letter (index 1) only, so
                # write a clean 1-bit glyph (drop any baked 2/3 shadow pixels).
                v = 1 if grid[y][x] == 1 else 0
                px[sheet_xy(variant, byte, x, y)] = v
                if v:
                    maxx = max(maxx, x)
        widths[byte] = (maxx + 2) if maxx >= 0 else MIN_WIDTH
    im.save(font_path(variant))

    with open(widths_path(variant), "w") as fp:
        fp.write("# byte(hex)\twidth\n")
        for b, v in sorted(widths.items()):
            fp.write(f"{b:02X}\t{v}\n")

    subprocess.run([sys.executable, "tools/loc/build_vi_widths.py"], check=True)
    return len(cells)


PAGE = r"""<!doctype html>
<html><head><meta charset="utf-8"><title>VI font editor</title>
<style>
  :root { --ink:#1a1a1a; }
  * { box-sizing: border-box; }
  body { margin:0; font:13px/1.4 system-ui,sans-serif; color:#222;
         background:#f4f4f7; display:flex; height:100vh; }
  #side { width:300px; padding:12px; border-right:1px solid #ddd; overflow:auto;
          background:#fafafb; display:flex; flex-direction:column; gap:10px; }
  #main { flex:1; padding:18px; overflow:auto; }
  h1 { font-size:15px; margin:0 0 4px; }
  select, button { font:inherit; padding:5px 9px; }
  button.primary { background:#2d6cdf; color:#fff; border:1px solid #2257bd;
                   border-radius:5px; cursor:pointer; }
  button.primary:disabled { opacity:.45; cursor:default; }
  #overview { image-rendering: pixelated; cursor:pointer; border:1px solid #ccc;
              background:#fff; }
  #editor { image-rendering: pixelated; cursor:crosshair; border:1px solid #bbb;
            background:#fff; touch-action:none; }
  .row { display:flex; align-items:center; gap:8px; flex-wrap:wrap; }
  .muted { color:#777; }
  #status { min-height:18px; color:#2257bd; }
  .big { font-size:28px; }
  kbd { background:#eee; border:1px solid #ccc; border-radius:3px; padding:0 4px; }
</style></head>
<body>
<div id="side">
  <h1>Vietnamese font editor</h1>
  <div class="row">
    <label>Variant
      <select id="variant"></select>
    </label>
  </div>
  <canvas id="overview"></canvas>
  <div class="muted">Click a glyph to edit it. <span id="dirtycount"></span></div>
  <button class="primary" id="save" disabled>Save changes</button>
  <div id="status"></div>
  <div class="muted">Click/drag in the big canvas to toggle pixels.<br>
    <kbd>←</kbd>/<kbd>→</kbd> prev/next glyph, <kbd>c</kbd> copy English.<br>
    Red line = your advance width. Green line = English width.<br>
    Blue tint = English ink (the target to trace). Blue line = hard bounds.</div>
</div>
<div id="main">
  <div class="row" style="margin-bottom:10px">
    <button id="prev">◀</button>
    <button id="next">▶</button>
    <span class="big" id="glyphchar"></span>
    <span class="muted" id="glyphinfo"></span>
  </div>
  <div class="row" style="margin-bottom:10px">
    <button id="copyref" title="Replace this glyph with the English one (key: c)">Copy English glyph</button>
    <label class="muted"><input type="checkbox" id="showref" checked> English overlay</label>
    <span class="muted" id="refinfo"></span>
  </div>
  <canvas id="editor"></canvas>
</div>
<script>
const S = 30;            // screen px per font pixel in the editor
let data = null, sel = 0;
const dirty = new Set();
const $ = id => document.getElementById(id);

async function load(variant) {
  data = await (await fetch('/api/data?variant=' + encodeURIComponent(variant))).json();
  dirty.clear(); updateDirty();
  sel = 0;
  drawOverview(); selectGlyph(0);
}

// Font palette: 0=background, 1=letter ink, 2/3=baked drop-shadow. Show/edit the
// letter (index 1) only; shadow renders as background but is preserved on save.
function inkColor(v) { return v === 1 ? '#1a1a1a' : '#ffffff'; }
function isInk(v) { return v === 1; }

const OVN = 16;          // glyphs per overview row
function ovStep() { return [data.glyphW + 1, data.glyphH + 1]; }
function drawOverview() {
  const c = $('overview'), gw = data.glyphW, gh = data.glyphH;
  const [sx, sy] = ovStep();
  const rows = Math.ceil(data.glyphs.length / OVN);
  c.width = OVN * sx; c.height = rows * sy;
  const ctx = c.getContext('2d');
  ctx.fillStyle = '#eaeaec'; ctx.fillRect(0, 0, c.width, c.height);
  for (const g of data.glyphs) {
    const ox = (g.byte % OVN) * sx, oy = ((g.byte / OVN) | 0) * sy;
    ctx.fillStyle = '#fff'; ctx.fillRect(ox, oy, gw, gh);
    for (let y = 0; y < gh; y++) for (let x = 0; x < gw; x++) {
      const v = g.px[y][x];
      if (v) { ctx.fillStyle = inkColor(v); ctx.fillRect(ox + x, oy + y, 1, 1); }
    }
  }
  // selection box
  ctx.strokeStyle = '#2d6cdf'; ctx.lineWidth = 1;
  ctx.strokeRect((sel % OVN) * sx - 0.5, ((sel / OVN) | 0) * sy - 0.5, gw + 1, gh + 1);
}

function selectGlyph(byte) {
  sel = (byte + data.glyphs.length) % data.glyphs.length;
  drawOverview();
  const g = data.glyphs[sel];
  $('glyphchar').textContent = g.char || '·';
  $('glyphinfo').textContent = 'byte 0x' + g.byte.toString(16).toUpperCase().padStart(2,'0')
      + '  ·  width ' + curWidth(g) + 'px' + (dirty.has(g.byte) ? '  · edited' : '');
  const hasRef = !!g.ref;
  $('copyref').disabled = !hasRef;
  if (!hasRef)
    $('refinfo').textContent = 'no English glyph';
  else if (g.refExact)
    $('refinfo').textContent = 'English width ' + refWidth(g) + 'px'
        + (refMatches(g) ? '  · matches ✓' : '');
  else
    $('refinfo').textContent = "base letter '" + g.refSrc + "' — copy, then add the accent";
  drawEditor();
}

// True when this glyph's ink is pixel-identical to the English reference.
function refMatches(g) {
  if (!g.ref) return false;
  for (let y = 0; y < data.glyphH; y++) for (let x = 0; x < data.glyphW; x++)
    if (isInk(g.px[y][x]) !== !!g.ref[y][x]) return false;
  return true;
}

function curWidth(g) {
  let maxx = -1;
  for (let y = 0; y < data.glyphH; y++) for (let x = 0; x < data.glyphW; x++)
    if (isInk(g.px[y][x])) maxx = Math.max(maxx, x);
  return maxx >= 0 ? maxx + 2 : data.minWidth;
}

function refWidth(g) {
  if (!g.ref) return 0;
  let maxx = -1;
  for (let y = 0; y < data.glyphH; y++) for (let x = 0; x < data.glyphW; x++)
    if (g.ref[y][x]) maxx = Math.max(maxx, x);
  return maxx >= 0 ? maxx + 2 : data.minWidth;
}

function drawEditor() {
  const g = data.glyphs[sel], gw = data.glyphW, gh = data.glyphH;
  const c = $('editor'); c.width = gw * S; c.height = gh * S;
  const ctx = c.getContext('2d');
  for (let y = 0; y < gh; y++) for (let x = 0; x < gw; x++) {
    ctx.fillStyle = inkColor(g.px[y][x]);
    ctx.fillRect(x * S, y * S, S, S);
  }
  // English reference overlay (the glyph to trace): tint cells where English has
  // ink. Cells you've already inked stay dark on top; blue-only cells are pixels
  // English has that you don't.
  if (g.ref && $('showref').checked) {
    ctx.fillStyle = 'rgba(45,108,223,0.30)';
    for (let y = 0; y < gh; y++) for (let x = 0; x < gw; x++)
      if (g.ref[y][x]) ctx.fillRect(x * S, y * S, S, S);
  }
  // grid
  ctx.strokeStyle = '#e2e2e2'; ctx.lineWidth = 1;
  for (let i = 0; i <= gw; i++) {
    ctx.beginPath(); ctx.moveTo(i*S+.5,0); ctx.lineTo(i*S+.5,gh*S); ctx.stroke();
  }
  for (let i = 0; i <= gh; i++) {
    ctx.beginPath(); ctx.moveTo(0,i*S+.5); ctx.lineTo(gw*S,i*S+.5); ctx.stroke();
  }
  // hard bounds (blue)
  if (data.bound) {
    ctx.strokeStyle = '#2d6cdf'; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.moveTo(data.bound[0]*S,0); ctx.lineTo(data.bound[0]*S,gh*S); ctx.stroke();
    ctx.beginPath(); ctx.moveTo(0,data.bound[1]*S); ctx.lineTo(gw*S,data.bound[1]*S); ctx.stroke();
  }
  // English advance width (green) — the target spacing to match
  if (g.ref) {
    const rw = refWidth(g);
    ctx.strokeStyle = '#1a9d4d'; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.moveTo(rw*S,0); ctx.lineTo(rw*S,gh*S); ctx.stroke();
  }
  // advance width (red)
  const w = curWidth(g);
  ctx.strokeStyle = '#eb4646'; ctx.lineWidth = 2;
  ctx.beginPath(); ctx.moveTo(w*S,0); ctx.lineTo(w*S,gh*S); ctx.stroke();
}

let painting = false, paintVal = 0;
function pixelAt(ev) {
  const c = $('editor'), r = c.getBoundingClientRect();
  const x = Math.floor((ev.clientX - r.left) / S);
  const y = Math.floor((ev.clientY - r.top) / S);
  if (x < 0 || y < 0 || x >= data.glyphW || y >= data.glyphH) return null;
  return [x, y];
}
function paint(ev) {
  const p = pixelAt(ev); if (!p) return;
  const g = data.glyphs[sel];
  if (g.px[p[1]][p[0]] === paintVal) return;
  g.px[p[1]][p[0]] = paintVal;
  dirty.add(g.byte); updateDirty();
  drawEditor(); drawOverview();
  $('glyphinfo').textContent = 'byte 0x' + g.byte.toString(16).toUpperCase().padStart(2,'0')
      + '  ·  width ' + curWidth(g) + 'px  · edited';
}
$('editor').addEventListener('pointerdown', e => {
  const p = pixelAt(e); if (!p) return;
  const g = data.glyphs[sel];
  paintVal = isInk(g.px[p[1]][p[0]]) ? 0 : 1;   // toggle target from first pixel
  painting = true; $('editor').setPointerCapture(e.pointerId); paint(e);
});
$('editor').addEventListener('pointermove', e => { if (painting) paint(e); });
window.addEventListener('pointerup', () => { painting = false; });

$('overview').addEventListener('click', e => {
  const r = e.target.getBoundingClientRect();
  const [sx, sy] = ovStep();
  const col = Math.floor((e.clientX - r.left) / sx);
  const row = Math.floor((e.clientY - r.top) / sy);
  if (col >= 0 && col < OVN) selectGlyph(row * OVN + col);
});
$('prev').onclick = () => selectGlyph(sel - 1);
$('next').onclick = () => selectGlyph(sel + 1);
$('showref').onchange = () => drawEditor();

// Replace the current glyph with the English reference (ink only), so its advance
// width recomputes to the English value on save. Leaves Vietnamese-only cells
// (no reference) untouched.
function copyEnglish() {
  const g = data.glyphs[sel];
  if (!g.ref) return;
  g.px = g.ref.map(row => row.map(v => v ? 1 : 0));
  dirty.add(g.byte); updateDirty();
  selectGlyph(sel); drawOverview();
}
$('copyref').onclick = copyEnglish;

window.addEventListener('keydown', e => {
  if (e.target.tagName === 'SELECT') return;
  if (e.key === 'ArrowLeft')  { selectGlyph(sel - 1); e.preventDefault(); }
  if (e.key === 'ArrowRight') { selectGlyph(sel + 1); e.preventDefault(); }
  if (e.key === 'c' || e.key === 'C') { copyEnglish(); e.preventDefault(); }
});

function updateDirty() {
  $('dirtycount').textContent = dirty.size ? dirty.size + ' edited' : '';
  $('save').disabled = dirty.size === 0;
}

$('save').onclick = async () => {
  $('save').disabled = true; $('status').textContent = 'Saving…';
  const cells = [...dirty].map(b => ({ byte: b, px: data.glyphs[b].px }));
  try {
    const res = await fetch('/api/save', {
      method: 'POST', headers: {'Content-Type':'application/json'},
      body: JSON.stringify({ variant: data.variant, cells })
    });
    const j = await res.json();
    if (j.ok) {
      dirty.clear(); updateDirty();
      $('status').textContent = `Saved ${j.changed} glyph(s) → ${j.font}. Rebuild: make firered_vi`;
      selectGlyph(sel);
    } else { $('status').textContent = 'Error: ' + j.error; $('save').disabled = false; }
  } catch (err) { $('status').textContent = 'Error: ' + err; $('save').disabled = false; }
};

(async () => {
  const variants = await (await fetch('/api/variants')).json();
  const vsel = $('variant');
  for (const v of variants) { const o = document.createElement('option'); o.value=o.textContent=v; vsel.appendChild(o); }
  vsel.onchange = () => {
    if (dirty.size && !confirm('Discard unsaved edits and switch variant?')) {
      vsel.value = data.variant; return;
    }
    load(vsel.value);
  };
  if (variants.length) load(variants[0]);
  else document.body.innerHTML = '<p style="padding:20px">No vietnamese_*.png fonts found. Run from the repo root.</p>';
})();
</script>
</body></html>"""


class Handler(BaseHTTPRequestHandler):
    variants = []

    def _send(self, code, body, ctype="application/json"):
        data = body if isinstance(body, bytes) else body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def log_message(self, *a):
        pass

    def do_GET(self):
        u = urlparse(self.path)
        if u.path == "/":
            return self._send(200, PAGE, "text/html; charset=utf-8")
        if u.path == "/api/variants":
            return self._send(200, json.dumps(self.variants))
        if u.path == "/api/data":
            variant = parse_qs(u.query).get("variant", [None])[0]
            if variant not in self.variants:
                return self._send(404, json.dumps({"error": "unknown variant"}))
            return self._send(200, json.dumps(read_data(variant)))
        return self._send(404, json.dumps({"error": "not found"}))

    def do_POST(self):
        if urlparse(self.path).path != "/api/save":
            return self._send(404, json.dumps({"error": "not found"}))
        try:
            length = int(self.headers.get("Content-Length", 0))
            payload = json.loads(self.rfile.read(length))
            variant = payload["variant"]
            if variant not in self.variants:
                raise ValueError("unknown variant")
            n = save_cells(variant, payload["cells"])
            self._send(200, json.dumps({"ok": True, "changed": n, "font": font_path(variant)}))
        except Exception as e:  # noqa: BLE001 - report any failure to the page
            self._send(200, json.dumps({"ok": False, "error": str(e)}))


def main():
    if not os.path.exists("charmap.txt"):
        sys.exit("Run from the repo root (charmap.txt not found).")
    variants = available_variants(sys.argv[1:])
    if not variants:
        sys.exit("No vietnamese_*.png fonts found under graphics/fonts/.")
    Handler.variants = variants
    server = ThreadingHTTPServer(("127.0.0.1", PORT), Handler)
    print(f"Font editor: http://127.0.0.1:{PORT}/   variants: {', '.join(variants)}")
    print("Ctrl-C to stop.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nstopped.")


if __name__ == "__main__":
    main()
