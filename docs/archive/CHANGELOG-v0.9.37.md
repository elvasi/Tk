# Tk v0.9.37

## Pure-Tk 32-bit bit operations

Added `stdlib/bitops.tk`, an executable Tk implementation of:

- `tk_bit_and`, `tk_bit_or`, `tk_bit_xor`, `tk_bit_not`
- `tk_bit_shl`, `tk_bit_shr` (logical right shift)
- `tk_bit_test`, `tk_bit_set`, `tk_bit_clear`, `tk_bit_toggle`
- `tk_bit_count` (population count), `tk_bit_extract`, `tk_bit_replace`
- `tk_u32_norm` for unsigned 32-bit normalization

### Semantics

- Inputs are normalized modulo 2^32, including negative values.
- Results are unsigned values in the range 0 through 2^32−1.
- Shift counts and bit indices must be in 0..31.
- Invalid shift counts and set/clear indices return -1; `tk_bit_test` returns false for an invalid index.
- Right shift is logical, not arithmetic.

### Important implementation boundary

These functions are implemented in Tk using integer arithmetic and loops. They are real executable library functions in the current language subset, but they are not native bitwise instructions and are not intended to match hardware bit-operation performance. The active bootstrap parser/evaluator still does not accept `&`, `|`, `^`, `<<`, `>>`, or unary `~` as bitwise expressions. Native operator lowering remains future compiler work.

### Verification

`make test` runs the library's edge-case tests through the Tk runtime, including alternating patterns, all-ones shifts, population counts and field extraction/replacement. `make test-native` builds and runs it as a standalone `.tke` using the current temporary C/GCC backend. Windows/MSYS2 verification remains separate unless run on that platform.
