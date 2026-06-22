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
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

from PIL import Image

CELL = 16          # font pixels per glyph cell (also the cell stride in the sheet)
COLS = 16          # glyph cells per row
ROWS = 16          # editable rows = bytes 0x00..0xFF (top half of the sheet)
MIN_WIDTH = 3      # advance for blank cells (e.g. space)
PORT = 8765

# Hard glyph bounds per variant (cols, rows the renderer actually uses); shown
# as blue guides so you stay inside them. None = full 16x16.
BOUNDS = {"small": (8, 13)}


def font_path(variant):
    return f"graphics/fonts/vietnamese_{variant}.png"


def widths_path(variant):
    return f"tools/loc/vi_widths_{variant}.tsv"


def byte_to_char():
    out = {}
    if os.path.exists("charmap.txt"):
        for line in open("charmap.txt", encoding="utf-8"):
            m = re.match(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
            if m:
                out[int(m.group(2), 16)] = m.group(1)
    layout = "tools/loc/vi_glyph_layout.tsv"
    if os.path.exists(layout):
        for line in open(layout, encoding="utf-8"):
            if line.startswith("#") or "\t" not in line:
                continue
            p = line.rstrip("\n").split("\t")
            if len(p) >= 2 and len(p[0]) == 1:
                out.setdefault(int(p[1], 16), p[0])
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


def read_data(variant):
    """Per-cell palette-index grids + labels/widths/bounds for the page."""
    im = Image.open(font_path(variant)).convert("P")
    px = im.load()
    b2c = byte_to_char()
    widths = load_widths(variant)
    glyphs = []
    for byte in range(ROWS * COLS):
        ix, iy = (byte % COLS) * CELL, (byte // COLS) * CELL
        grid = [[px[ix + xx, iy + yy] for xx in range(CELL)] for yy in range(CELL)]
        glyphs.append({
            "byte": byte,
            "char": b2c.get(byte, ""),
            "width": widths.get(byte, 0),
            "px": grid,
        })
    return {
        "variant": variant,
        "cell": CELL,
        "cols": COLS,
        "rows": ROWS,
        "bound": BOUNDS.get(variant),
        "minWidth": MIN_WIDTH,
        "glyphs": glyphs,
    }


def save_cells(variant, cells):
    """cells: [{byte, px: 16x16 palette indices}]. Writes PNG + widths + header."""
    im = Image.open(font_path(variant)).convert("P")
    px = im.load()
    widths = load_widths(variant)
    for cell in cells:
        byte = cell["byte"]
        grid = cell["px"]
        ix, iy = (byte % COLS) * CELL, (byte // COLS) * CELL
        maxx = -1
        for yy in range(CELL):
            for xx in range(CELL):
                v = grid[yy][xx]
                px[ix + xx, iy + yy] = v
                if v:
                    maxx = max(maxx, xx)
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
    <kbd>←</kbd>/<kbd>→</kbd> prev/next glyph.
    Red line = advance width (auto from ink). Blue = hard bounds.</div>
</div>
<div id="main">
  <div class="row" style="margin-bottom:10px">
    <button id="prev">◀</button>
    <button id="next">▶</button>
    <span class="big" id="glyphchar"></span>
    <span class="muted" id="glyphinfo"></span>
  </div>
  <canvas id="editor"></canvas>
</div>
<script>
const S = 30;            // screen px per font pixel in the editor
const OVS = 16;          // screen px per glyph in the overview (1px/font-px)
let data = null, sel = 0;
const dirty = new Set();
const $ = id => document.getElementById(id);

async function load(variant) {
  data = await (await fetch('/api/data?variant=' + encodeURIComponent(variant))).json();
  dirty.clear(); updateDirty();
  sel = 0;
  drawOverview(); selectGlyph(0);
}

function inkColor(v) { return v === 1 ? '#1a1a1a' : v === 0 ? '#ffffff' : '#d05a9a'; }
function isInk(v) { return v !== 0; }

function drawOverview() {
  const c = $('overview'), n = data.cols, cell = data.cell;
  c.width = n * OVS; c.height = data.rows * OVS;
  const ctx = c.getContext('2d');
  ctx.fillStyle = '#fff'; ctx.fillRect(0, 0, c.width, c.height);
  for (const g of data.glyphs) {
    const gx = (g.byte % n) * OVS, gy = ((g.byte / n) | 0) * OVS;
    for (let y = 0; y < cell; y++) for (let x = 0; x < cell; x++) {
      const v = g.px[y][x];
      if (v) { ctx.fillStyle = inkColor(v); ctx.fillRect(gx + x, gy + y, 1, 1); }
    }
  }
  // selection box
  ctx.strokeStyle = '#2d6cdf'; ctx.lineWidth = 1;
  ctx.strokeRect((sel % n) * OVS + 0.5, ((sel / n) | 0) * OVS + 0.5, OVS - 1, OVS - 1);
}

function selectGlyph(byte) {
  sel = (byte + data.glyphs.length) % data.glyphs.length;
  drawOverview();
  const g = data.glyphs[sel];
  $('glyphchar').textContent = g.char || '·';
  $('glyphinfo').textContent = 'byte 0x' + g.byte.toString(16).toUpperCase().padStart(2,'0')
      + '  ·  width ' + curWidth(g) + 'px' + (dirty.has(g.byte) ? '  · edited' : '');
  drawEditor();
}

function curWidth(g) {
  let maxx = -1;
  for (let y = 0; y < data.cell; y++) for (let x = 0; x < data.cell; x++)
    if (isInk(g.px[y][x])) maxx = Math.max(maxx, x);
  return maxx >= 0 ? maxx + 2 : data.minWidth;
}

function drawEditor() {
  const g = data.glyphs[sel], cell = data.cell;
  const c = $('editor'); c.width = cell * S; c.height = cell * S;
  const ctx = c.getContext('2d');
  for (let y = 0; y < cell; y++) for (let x = 0; x < cell; x++) {
    ctx.fillStyle = inkColor(g.px[y][x]);
    ctx.fillRect(x * S, y * S, S, S);
  }
  // grid
  ctx.strokeStyle = '#e2e2e2'; ctx.lineWidth = 1;
  for (let i = 0; i <= cell; i++) {
    ctx.beginPath(); ctx.moveTo(i*S+.5,0); ctx.lineTo(i*S+.5,cell*S); ctx.stroke();
    ctx.beginPath(); ctx.moveTo(0,i*S+.5); ctx.lineTo(cell*S,i*S+.5); ctx.stroke();
  }
  // hard bounds (blue)
  if (data.bound) {
    ctx.strokeStyle = '#2d6cdf'; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.moveTo(data.bound[0]*S,0); ctx.lineTo(data.bound[0]*S,cell*S); ctx.stroke();
    ctx.beginPath(); ctx.moveTo(0,data.bound[1]*S); ctx.lineTo(cell*S,data.bound[1]*S); ctx.stroke();
  }
  // advance width (red)
  const w = curWidth(g);
  ctx.strokeStyle = '#eb4646'; ctx.lineWidth = 2;
  ctx.beginPath(); ctx.moveTo(w*S,0); ctx.lineTo(w*S,cell*S); ctx.stroke();
}

let painting = false, paintVal = 0;
function pixelAt(ev) {
  const c = $('editor'), r = c.getBoundingClientRect();
  const x = Math.floor((ev.clientX - r.left) / S);
  const y = Math.floor((ev.clientY - r.top) / S);
  if (x < 0 || y < 0 || x >= data.cell || y >= data.cell) return null;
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
  const x = Math.floor((e.clientX - r.left) / OVS);
  const y = Math.floor((e.clientY - r.top) / OVS);
  selectGlyph(y * data.cols + x);
});
$('prev').onclick = () => selectGlyph(sel - 1);
$('next').onclick = () => selectGlyph(sel + 1);
window.addEventListener('keydown', e => {
  if (e.target.tagName === 'SELECT') return;
  if (e.key === 'ArrowLeft')  { selectGlyph(sel - 1); e.preventDefault(); }
  if (e.key === 'ArrowRight') { selectGlyph(sel + 1); e.preventDefault(); }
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
