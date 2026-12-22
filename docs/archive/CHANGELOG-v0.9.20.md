# Tk v0.9.20 — Tk operator type rules foundation

## Added

- `type_rules.tk`: Tk-written tk operator type rules foundation model.
- Regression source: `tests/type_rules.tk`.
- Added interpreter and native `.tke` checks to `make test` and `make test-native`.

## Scope

Adds a Tk-written operator typing table for integer, float, string and boolean operations, unary operators and exact assignment compatibility. It is not yet integrated into the legacy compiler type checker.

## Bootstrap boundary

No C source or non-Tk feature implementation was added. The existing C bootstrap and GCC-based native backend remain legacy temporary infrastructure.
