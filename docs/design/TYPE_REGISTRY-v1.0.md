# Tk 1.0 Type Registry Contract (v0.9.27–v0.9.28)

Status: frozen design contract plus scalar Tk decision models. This is not a
runtime allocation implementation. The active bootstrap does not yet support
mutable indexed storage or dynamic arrays in Tk.

## Canonical IDs

Primitive IDs are stable and reserved before user-defined types:

| ID | Type | Size | Align |
|---:|---|---:|---:|
| 0 | void | 0 | 1 (ZST storage convention) |
| 1 | bool | 1 | 1 |
| 2–5 | u8, u16, u32, u64 | 1, 2, 4, 8 | 1, 2, 4, 8 |
| 6–9 | i8, i16, i32, i64 | 1, 2, 4, 8 | 1, 2, 4, 8 |
| 10–11 | f32, f64 | 4, 8 | 4, 8 |
| 12 | usize | 8 | 8 |

ID 13 is the first non-primitive type ID. `str` is not a primitive scalar;
it will be a standard-library type/descriptor once its representation is
implemented.

## Registry behavior

- IDs are append-only and never recycled during a compilation unit.
- Primitive descriptors are seeded in the exact order above.
- Composite type creation first performs canonical-key lookup; a match reuses
  the existing ID, otherwise a new ID is appended.
- Array key: `(kind, element_type_id, element_count, explicit_alignment)`.
- Slice key: `(kind, element_type_id)`; count and explicit alignment are zero.
- Struct and enum identity is nominal in 1.0: declaration identity is the key.
  Their field/variant details are stored in metadata pools.
- A failed capacity/overflow check must not consume an ID.
- Registry mutation is compilation-local and deterministic for a fixed source
  traversal order.

## Storage ABI

`TypeDesc` remains 16 bytes and `FieldLayout` remains 12 bytes as defined in
`TYPE_LAYOUT-v0.9.26.md`. The descriptor's `meta_idx` points into a typed
metadata pool. `extra` is kind-specific flags/count data only; it must not be
used as a lossy substitute for a second 32-bit identity component.

The runtime implementation will use append-only flat pools:

- `TypeDesc[]`: canonical type records.
- `FieldLayout[]`: struct fields in declaration order.
- `TypeMeta[]`: 16-byte tagged records: `kind:u8@0`, `flags:u8@1`,
  `reserved:u16@2`, `data0:u32@4`, `data1:u32@8`, `reserved2:u32@12`.
  Array metadata stores element ID/count; slice metadata stores element ID
  with `data1=0`; struct metadata stores first-field/field-count; enum
  metadata stores first-variant/variant-count.
- `VariantMeta[]`: 16-byte records: `name_tok:u32@0`,
  `first_payload_type:u32@4`, `payload_count:u16@8`, `flags:u16@10`,
  `discriminant:u32@12`. Unit variants use zero payload count and a valid
  first-payload sentinel of zero.

These proposed metadata layouts are now explicit design contracts, but still
require implementation-level ABI tests before being frozen as executable ABI.
`TypeDesc.extra` is reserved for small kind-specific flags; array count and
other identity-bearing values live in the metadata pool, never truncated into
`extra`.

## Transaction rule

Composite insertion is logically transactional: validate all referenced type
IDs, layout, metadata capacity and TypeDesc capacity first. Commit metadata and
field/variant pool lengths only after every check succeeds. On failure, all
pool lengths and the next type ID remain unchanged.

## Current implementation boundary

`compiler/type_registry_model.tk` checks stable ID ordering, capacity rules and
structural key equality. `compiler/primitive_types.tk` checks the primitive
catalog. Neither owns a mutable registry. True interning requires Tk dynamic
storage, indexing, append and mutation primitives; no fixed-size pretend table
will be reported as a dynamic implementation.

