# Tk v0.9.39

## Signed 64-bit bitwise primitives

Added pure-Tk signed 64-bit bitwise functions to `stdlib/bitops.tk`:

- `tk_i64_bit_and`, `tk_i64_bit_or`, `tk_i64_bit_xor`, `tk_i64_bit_not`
- `tk_i64_bit_test` for bit positions 0..63
- `tk_i64_bit_count` for population count

The implementation splits the signed 64-bit bit pattern into two unsigned 32-bit limbs, applies the existing tested 32-bit operations to each limb, then reassembles the signed result. This avoids relying on unsigned-64 support in the current Tk subset.

This adds working pure-Tk functions, not native `&`, `|`, `^`, or `~` syntax. Native operator parsing and lowering remain unimplemented in the active bootstrap compiler.

## Verification

Regression coverage includes -1, zero, INT64_MIN, INT64_MAX via NOT, high-bit tests, limb boundaries, and population-count vectors. Run `make test` and `make test-native`.
