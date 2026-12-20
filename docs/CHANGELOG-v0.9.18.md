# Tk v0.9.18 — Tk parser state foundation

## Added

- `parser_state.tk`: Tk-written tk parser state foundation model.
- Regression source: `tests/parser_state.tk`.
- Added interpreter and native `.tke` checks to `make test` and `make test-native`.

## Scope

Adds parser phase validation, bounded nesting-depth transitions, prefix/infix phase transitions, completion and error-recovery state rules. It models state only; it does not allocate a parser stack or consume tokens.

## Bootstrap boundary

No C source or non-Tk feature implementation was added. The existing C bootstrap and GCC-based native backend remain legacy temporary infrastructure.
