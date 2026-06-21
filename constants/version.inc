	.ifdef FIRERED
	.equiv GAME_VERSION, 4
	.else
	.equiv GAME_VERSION, 5
	.endif

// The language macro is defined for the C preprocessor (-D$(GAME_LANGUAGE)),
// so resolve GAME_LANGUAGE here rather than with the assembler's .ifdef.
// Modern binutils (>=2.46) rejects the cpp-substituted ".ifdef 1".
#if defined(ENGLISH) || defined(VIETNAMESE)
	.equiv GAME_LANGUAGE, 2
#elif defined(GERMAN)
	.equiv GAME_LANGUAGE, 5
#endif
