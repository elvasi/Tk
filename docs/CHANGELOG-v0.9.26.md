# Tk v0.9.26 — Canonical Type Layout Foundation

- Added `compiler/type_layout.tk`, a pure-Tk model for stable TypeKind IDs,
  TypeDesc/FieldLayout ABI schemas, checked alignment arithmetic, fixed-array
  and slice layouts, incremental struct field placement, and tagged-enum layout.
- Defined TypeDesc as 16 bytes and FieldLayout as 12 bytes. These are semantic
  metadata records and do not replace the separate 8-byte token descriptor.
- Added explicit alignment support (1–64 bytes), u32 size/offset overflow
  rejection, zero-sized type behavior, nested-array stride checks, enum tag
  width thresholds and aligned payload offsets.
- Added `tests/type_layout.tk` and Makefile interpreter/native test entries.
- Updated the project status to report TYPE_LAYOUT_MODEL as a foundation.
- This is not active parser/typechecker integration: dynamic Tk type tables,
  source-level array/slice/struct/enum syntax, runtime storage, indexing and
  native composite lowering remain pending.
- No C source or new non-Tk feature implementation was added. The existing
  C11 bootstrap and temporary C/GCC native backend remain legacy infrastructure.
