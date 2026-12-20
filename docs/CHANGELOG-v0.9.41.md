# Tk v0.9.41

## Streaming operator-byte recognition

Added a Tk-written operator recognizer to both the compiler-side streaming lexer module and its regression test copy. It recognizes the complete 22-operator registry at the byte-pair boundary: nine two-byte operators use longest-match, single-byte operators fall back without consuming the next byte, and `//` / `/*` are reserved for comment handling rather than emitted as division operators.

The API is explicit about whether a second byte is available, the emitted stable operator ID, token width, and whether the caller must reprocess the second byte. Regression cases cover equality, inequality, shifts, logical pairs, arrow, bitwise fallback, unary bitwise NOT, invalid bytes and comment priority.

## Boundary

This improves the Tk-written streaming lexer component. It does **not** make the active bootstrap lexer use this module, does not add whole-file source reading or token-array allocation, and does not integrate the parser. Those remain separate compiler-integration tasks.
