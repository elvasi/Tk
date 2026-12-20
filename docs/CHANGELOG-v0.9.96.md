# Tk v0.9.96

## Self-hosting compiler: executable lexer stage 1

- Added `compiler/selfhost_lexer.tk`, a Tk-written scanner that consumes a packed ASCII byte cell.
- Added identifier, integer, string, punctuation, and operator token recognition.
- Added whitespace skipping, two-character operator recognition, source offsets, token lengths, and invalid/unterminated-input checks.
- Added interpreter and native executable regression coverage to the Makefile.

## Verified limits

- Source fragment capacity is seven bytes because the current runtime has no indexed dynamic byte storage.
- The caller supplies packed bytes; this lexer does not read files.
- Token records are returned individually; there is no token vector.
- This does not yet parse a full Tk program or replace the legacy C bootstrap compiler.
