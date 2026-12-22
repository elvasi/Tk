# Tk v0.9.26 — Release Checkpoint

## Delivered

- Pure-Tk canonical type-layout model in `compiler/type_layout.tk`.
- Stable TypeKind IDs: Prim=0, Array=1, Slice=2, Struct=3, Enum=4.
- Documented 16-byte TypeDesc and 12-byte FieldLayout metadata ABIs.
- Checked alignment rounding, u32 overflow, array element stride, explicit
  alignment, fixed 16-byte slice layout, incremental struct field placement,
  enum tag-width selection and aligned enum payload placement.
- Regression program in `tests/type_layout.tk`.
- Interpreter and native `.tke` targets integrated into the Makefile.
- ABI specification in `docs/TYPE_LAYOUT-v0.9.26.md`.

## Verification performed in this build environment

- `make test`: PASS.
- `make test-native`: PASS.
- `compiler/type_layout.tk` interpreter run: PASS.
- `tests/type_layout.tk` interpreter run: PASS.
- Both layout programs built and executed as native `.tke` files: PASS.
- Existing `src/tk.c` was not modified.

The native `.tke` files tested here are Linux x86-64 ELF executables produced
by the current temporary C/GCC bootstrap backend. This does not verify Windows
MSYS2 behavior or independent native code generation.

## Not delivered / still pending

- Runtime materialization of TypeDesc and FieldLayout tables.
- Dynamic arrays in Tk itself.
- Source parser support for `[T; N]`, `[]T`, `struct`, `enum` and indexing.
- Semantic analyzer/typechecker integration.
- Actual aggregate storage, field access, indexing or native composite lowering.
- Windows/MSYS2 test run by the project owner.

## Scope boundary

This checkpoint completes a tested Tk-written layout arithmetic foundation,
not the complete v0.9.26 composite-language feature set. Continue v0.9.26 work
with descriptor-table integration only after the current Tk runtime gains the
required dynamic storage primitives; do not mark composite syntax implemented.
