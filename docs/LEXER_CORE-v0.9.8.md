# Tk v0.9.8 — Lexer core foundation

## Implemented in Tk source

- ASCII byte classification for letters/underscore, digits, whitespace, newline,
  quotes, backslash, slash, star, dot, operators, punctuation and other bytes.
- Incremental state transitions for identifiers, integer/fraction literals,
  strings and escapes, line comments, block comments and operator runs.
- Token-kind lookup for token-producing states.
- Explicit transition contract: when a token state transitions to idle because
  the current byte is a delimiter, the caller must emit the token and reprocess
  that same byte from idle.
- Invalid newline inside a quoted string transitions to the error state.

## Deliberate limitations

This is a Tk-written byte classifier and finite-state lexer core, not yet a
complete source-file lexer. The current v0.7 bootstrap has no indexed string or
byte-buffer API, dynamic token array, source-file read API, or source-span data
structure. Therefore this module receives one byte class at a time and does not
open `.tk` files, iterate over their bytes, emit a token array, or track line and
column positions.

The classifier currently recognizes ASCII only. UTF-8 identifier policy and
Unicode diagnostics remain future work. Numeric scanning currently models an
integer with an optional fractional part; exponent notation and numeric suffixes
are not implemented. Operator runs are grouped but longest-match validation
against the operator table is not yet implemented.

## Tests

`compiler/lexer_core.tk` includes self-tests. `tests/lexer_core.tk` independently
checks representative classifications and state transitions. Both are included
in interpreter and native test targets.

## Bootstrap status

No C source was changed or added. The existing compiler remains the C11 v0.7.0
bootstrap and the existing native backend still generates temporary C and calls
the host compiler. This release does not provide self-hosting or toolchain
independence.

