# Tk v0.9.28 — Primitive Type Catalog

- Added `compiler/primitive_types.tk` with 13 stable primitive IDs.
- Defined 64-bit LP64/LLP64 size and alignment for integer, float, bool,
  void and usize primitives.
- Added positive/negative catalog regression coverage.
- Primitive catalog is a Tk-written model; active parser/typechecker wiring
  remains pending.
