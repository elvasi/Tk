# Tk v0.9.76–v0.9.80 development changelog

## v0.9.76 — lexer byte-class corrections
- Added `^` and `~` to the operator-byte class in the Tk-written lexer core and streaming lexer.
- Added `[` and `]` to punctuation-byte classification.
- Added regressions for both operator and bracket classes.

## v0.9.77 — stable punctuation IDs
- Added stable stream punctuation IDs for parentheses, braces, comma, colon, semicolon, member dot, and square brackets.
- Added explicit tests for all ten punctuation IDs and unknown-byte rejection.
- Dot is emitted as punctuation when the stream is idle; inside an integer token it remains the decimal separator.

## v0.9.78 — EOF finalization contract
- Added `tk_stream_eof_error` to distinguish clean EOF from incomplete strings, escapes, and block comments.
- Confirmed line-comment EOF is valid and completed identifier/integer/fraction/operator states do not become errors.

## v0.9.79 — token vocabulary synchronization
- Extended the token lexeme table with `.`, `[` and `]` as punctuation.
- Extended the front-end punctuation table with IDs 8–10, preserving the original seven IDs.
- Updated regression checks and lexeme/punctuation counts.

## v0.9.80 — integrated scanner-contract regression checkpoint
- Added cross-checks for XOR/NOT classification, member-dot emission, array-bracket emission, punctuation IDs, token lengths, and EOF finalization.
- Updated project status and documentation with the exact implementation boundary.

## Verification and limitations
- `make test`: PASS on Linux x86-64.
- `make test-native`: PASS on Linux x86-64.
- Independently built and executed native `.tke` test programs for `compiler/lexer_core.tk`, `compiler/lexer_stream.tk`, `compiler/token_model.tk`, `compiler/front_end_tables.tk`, and `tests/lexer_stream.tk`: PASS.
- Windows/MSYS2: not tested in this environment.
- Active `src/tk.c` bootstrap was not modified.
- The scanner remains an incremental byte-state contract. Tk still has no native indexed byte buffer, dynamic token storage, or Tk-native source-file input; the parser does not consume this stream. Native `.tke` builds still generate C and invoke the host C compiler.
