	.ifdef FIRERED
	.equiv GAME_VERSION, 4
	.else
	.equiv GAME_VERSION, 5
	.endif

// NOTE: There is intentionally no assembler `GAME_LANGUAGE` symbol here.
// GAME_LANGUAGE is a C-preprocessor macro (see constants/global.h), and this
// file is run through the C preprocessor, so any assembly that needs the
// language gets it from that macro. Defining it again with `.equiv` would
// expand to `.equiv (LANGUAGE_X), ...` and fail to assemble.
