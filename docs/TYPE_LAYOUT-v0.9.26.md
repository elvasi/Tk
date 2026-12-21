# Tk v0.9.26 — Canonical Type Descriptor and Layout ABI

Status: design contract plus Tk-written arithmetic model. The current bootstrap
still has no dynamic Tk-owned type table and does not parse or lower composite
language types. Passing model tests do not imply parser/typechecker integration.

## Target

64-bit LP64/LLP64. `usize` and pointers are 8 bytes. All sizes and offsets are
bounded to `u32` in this milestone. Supported explicit alignment values are
1, 2, 4, 8, 16, 32 and 64 bytes.

## Descriptor records

`TypeKind` IDs are stable: `Prim=0`, `Array=1`, `Slice=2`, `Struct=3`,
`Enum=4`.

`TypeDesc` is 16 bytes, alignment 4:

| Offset | Field | Width |
|---:|---|---:|
| 0 | kind | u8 |
| 1 | flags | u8 |
| 2 | align | u16 |
| 4 | size | u32 |
| 8 | meta_idx | u32 |
| 12 | extra | u32 |

`FieldLayout` is 12 bytes, alignment 4: `name_tok:u32` at 0,
`type_id:u32` at 4, `offset:u32` at 8. These semantic records are not the
8-byte token descriptor; token storage remains a separate ABI.

## Layout semantics

For every type, `size` is its payload/storage size, `align` is its required
base alignment, and `stride = align_up(size, align)`. `align_up(v,a)` accepts
only supported power-of-two alignments and rejects `u32` overflow.

- Fixed array `[T; N]`: `size = N * stride(T)`; alignment is the maximum of
element alignment and explicit array alignment. Its own stride is calculated
separately, so an explicit array alignment may add tail padding to stride but
not to the element storage size.
- Slice `[]T`: `{ ptr:usize, len:usize }`, size 16, alignment 8.
- Struct: declaration-order fields. Each field offset is `align_up(previous_end,
field_align)`; end is offset plus field size. Struct alignment is the maximum
field/explicit alignment; final size is `align_up(last_end, struct_align)`.
- Empty struct: size 0, alignment 1 unless explicitly aligned.
- Zero-length array: size 0, alignment retains the element alignment (or
larger explicit array alignment).
- Enum: tag width is u8 for 1–256 variants, u16 for 257–65536, otherwise u32.
Payload offset is `align_up(tag_size, max_payload_align)`. Every variant shares
that payload offset. Overall alignment is the maximum of tag, payload and
explicit alignments; total size rounds payload end up to that alignment.

## Implementation boundary

`compiler/type_layout.tk` contains pure-Tk validation and checked arithmetic.
Because the current bootstrap has no dynamic arrays or user-defined Tk structs,
struct field placement is exposed as incremental scalar operations. The active
parser, semantic analyzer, type table allocation, runtime storage, indexing and
native lowering remain pending.

## Verification matrix

`tests/type_layout.tk` covers descriptor validity, alignment rounding and
overflow, `[u8;16]`, `[u64;4]`, zero-length arrays, slice layout, padded struct
field offsets, explicit struct/array alignment, nested arrays, empty structs,
enum payload alignment and discriminant-width thresholds. Interpreter and
native `.tke` parity are release gates; Windows/MSYS2 verification remains a
separate user-side gate.

