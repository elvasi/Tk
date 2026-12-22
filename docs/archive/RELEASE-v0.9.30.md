# Tk v0.9.30 — Five-Version Engineering Checkpoint

## Delivered

- Type registry contract and canonical type interning decision model.
- Stable 13-entry primitive type catalog for 64-bit targets.
- AST index and field-access node kinds, with postorder shape/reference checks.
- Postfix expression model for call/index/field chaining.
- Composite semantic model for array element validation, index types, bounds,
  assignment identity and literal-length checks.
- Canonical Tk 1.0 EBNF update and type-registry ABI/transaction design.
- Interpreter and native `.tke` regression targets integrated into Makefile.

## Verification in this build environment

- `make test`: PASS after v0.9.27–v0.9.30 additions.
- `make test-native`: PASS after v0.9.27–v0.9.30 additions.
- New registry, primitive, postfix and semantic model programs pass in the
  interpreter and as native `.tke` executables.
- AST index/field validation passes in interpreter and native execution.
- `src/tk.c` was not modified.

These results are Linux x86-64 results using the existing C11 bootstrap and
its temporary C/GCC native backend. Windows/MSYS2 remains unverified.

## Not delivered

- Dynamic Tk arrays, mutable indexed storage or a real arena-backed TypeDesc
  registry.
- Whole-file lexer/token allocation or parser consumption of tokens.
- Source-level `[T; N]`, `[]T`, array literals, structs, enums or indexing.
- Integrated semantic type checker, aggregate runtime storage or native
  composite code generation.
- Independent native code generation without the temporary C/GCC backend.

## Next engineering gate

Implement the minimum Tk storage substrate first: typed dynamic arrays or
append-only buffers, indexed read/write, capacity growth, overflow-safe
allocation, and Arena/Region ownership. Then materialize the TypeDesc,
FieldLayout and metadata pools. Do not simulate a dynamic registry with a
fixed-capacity scalar model and call it complete.

The type metadata pool proposal uses 16-byte TypeMeta and 16-byte VariantMeta
records; implementation-level layout tests are still required before these
records become frozen executable ABI.
