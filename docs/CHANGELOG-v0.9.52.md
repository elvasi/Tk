# Tk v0.9.52 development changelog

## Exact 64-bit comparison helpers

Added three pure-Tk helpers to `stdlib/bitops.tk`:

- `tk_i64_bit_cmp(a, b)`: exact signed comparison, returning -1, 0, or 1.
- `tk_u64_bit_cmp(a, b)`: exact unsigned comparison of the same 64-bit bit patterns.
- `tk_i64_bit_eq(a, b)`: exact equality check.

Each helper compares the high and low 32-bit limbs independently. Every limb is exactly representable by the current numeric comparison path, so values adjacent above 2^53 remain distinguishable. Regression cases cover adjacent positive and negative values around the 2^53 precision boundary, signed extrema, and unsigned interpretation of the sign bit.

## Important limitation

This is a standard-library workaround, not a compiler fix. The legacy bootstrap evaluator still converts integer operands to `double` for built-in `<`, `<=`, `>`, and `>=` comparisons (and mixed numeric equality). Those built-in operators can therefore lose precision for large integers. Fixing that behavior requires changing the active compiler/runtime and is not claimed in this release.

## Verification

- `make test`: PASS
- `make test-native`: PASS
- Linux x86-64
- Windows/MSYS2: not verified
- Active C bootstrap source: unchanged
- Native `.tke` build still uses generated C and a host C compiler
