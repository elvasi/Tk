# Tk v0.9.109 — Tk-written whole-file scanner

- Added `compiler/file_scanner.tk`, a scanner written in Tk itself. It reads real files with `fs.read`, scans source bytes with `len(text)` / `text[i]`, and stores packed tokens in a Tk integer array built with `push`.
- Token kinds: identifier, number, punctuation, operator, string, and error. Packed tokens carry kind, byte length, and byte start offset.
- The scanner skips whitespace, line comments, and block comments; handles escaped quotes in strings; recognises two-character operators including `->` and `=>`; and reports unterminated strings / unclosed block comments as error tokens.
- Its self-test scans its own source (`compiler/file_scanner.tk`, 5,863 bytes at introduction) and `examples/hello.tk`, with zero error tokens, in both the interpreter and a native `.tke` executable. It is wired into `make test` and `make test-native`; run it from the repository root so its relative paths resolve.
- This is the first whole-file Tk-written scanner in the active subset. It is not yet the compiler's lexer: the C bootstrap still lexes/parses programs, there is no module loader to import the scanner, keyword classification and line/column diagnostics are not included yet, and `push` copies the array each time, so scanning is quadratic in token count until capacity-aware growth exists.
