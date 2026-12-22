# Tk v0.9.19 — Tk AST graph validation foundation

## Added

- `ast_validate.tk`: Tk-written tk ast graph validation foundation model.
- Regression source: `tests/ast_validate.tk`.
- Added interpreter and native `.tke` checks to `make test` and `make test-native`.

## Scope

Adds postorder AST child-reference validation and node-shape checks for leaf, unary, binary and call nodes. The lower-child-ID rule prevents cycles in a future postorder tree; actual node storage/traversal is not implemented.

## Bootstrap boundary

No C source or non-Tk feature implementation was added. The existing C bootstrap and GCC-based native backend remain legacy temporary infrastructure.
