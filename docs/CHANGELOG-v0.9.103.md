# Tk v0.9.103 — Canonical grammar and vocabulary

## Implemented

- Synchronized `spec/TK-1.0.ebnf` with the compact canonical spellings in `vocab/core.tkv`.
- Canonical control-flow spellings are `els`, `whl`, `ret`, `brk`, and `cnt`.
- Added canonical declaration/type vocabulary for `stc`, `enm`, `mtc`, `typ`, `opt`, `res`, `bol`, `chr`, `byt`, and `v0d`.
- Preserved operator IDs 1–22 and punctuation IDs 1–10.
- Promoted `compiler/front_end_tables.tk` to the sole lexeme-to-ID registry.
- Reduced `compiler/token_model.tk` to token-kind metadata; it no longer duplicates keyword/operator/punctuation lexeme mappings.
- Removed the redundant `compiler/keyword_table.tk` and `tests/frontend_contract.tk` registries and their Makefile build/test entries.

## Explicit limitations

- This is specification and registry consistency work, not a complete parser implementation.
- The active C bootstrap remains v0.7.0 and continues to parse legacy `else`, `while`, and `return` forms. Compact v1 spellings are not yet accepted by that parser.
- `stc`, `enm`, `mtc`, `typ`, generic types, casts, arrays and slices remain grammar specifications, not active compiler features.
- Dynamic allocation, Tk-native file I/O, IR, and standalone PE32+/ELF output remain unimplemented.

## Verification

See the release checkpoint for exact build/test results. Windows verification is pending for this release.
