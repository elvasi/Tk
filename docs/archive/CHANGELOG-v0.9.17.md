# Tk v0.9.17 — Tk token cursor foundation

## Added

- `token_cursor.tk`: Tk-written tk token cursor foundation model.
- Regression source: `tests/token_cursor.tk`.
- Added interpreter and native `.tke` checks to `make test` and `make test-native`.

## Scope

Adds zero-based token cursor bounds, peek, advance, rewind, EOF, distance and skip rules. It models cursor decisions over a future token store; it does not allocate or access a token array.

## Bootstrap boundary

No C source or non-Tk feature implementation was added. The existing C bootstrap and GCC-based native backend remain legacy temporary infrastructure.
