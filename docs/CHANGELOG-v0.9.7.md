# Tk v0.9.7 — Tk-written Token Model

## Added

- `compiler/token_model.tk`: Tk-written token-kind registry v1.
- Stable token-kind IDs for identifier, integer, float, string, keyword, operator, punctuation, EOF and invalid tokens.
- Tk-written exact-lexeme classification for the 10 current keywords, 16 operators and 7 punctuation marks.
- `tests/token_model.tk` for token-kind and lexeme-classification regression checks.
- Expanded `project/status.tks` with 13 subsystem records and a separate token-model status.

## Important boundary

This release does not implement a character-by-character lexer. `tk_token_lexeme_kind` classifies only exact lexemes already in the current vocabulary tables. It cannot split arbitrary source text, scan numeric literals, decode strings, skip comments or report source positions. Those require string indexing/slicing and a scanner implementation in Tk.

The legacy C bootstrap and C/GCC native backend remain in place. No new language feature implementation was added in C; the token model and tests are `.tk` source.
