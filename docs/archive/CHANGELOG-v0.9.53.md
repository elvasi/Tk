# Tk v0.9.53 development changelog

## 64-bit bit-field and bit-scan helpers

Extended `stdlib/bitops.tk` with executable pure-Tk operations:

- `tk_i64_bit_extract(value, start, width)` extracts a checked 1–64-bit field using logical shifts and limb-wise masks.
- `tk_i64_bit_replace(value, start, width, replacement)` replaces a field while preserving bits outside the selected range.
- `tk_i64_bit_count_trailing_zeros(value)` and `tk_i64_bit_count_leading_zeros(value)` return 64 for a zero bit pattern.
- `tk_i64_bit_is_power_of_two(value)` tests the 64-bit pattern, including the sign-bit-only pattern (`i64::MIN`) as one set bit.

Regression tests cover low and high limbs, a field crossing the 32-bit boundary, full-width fields, invalid ranges, preservation of surrounding bits, zero input, and the sign bit.

## Correctness fix discovered by the new tests

The cross-limb regression exposed an existing defect in `tk_i64_bit_shr`: the carry from the high 32-bit limb used the wrong modulus. Corrected the carry calculation to use the low `count` bits of the high limb, shifted into the upper part of the low limb. Added explicit right-shift cases at 28, 31, and 32 bits.

## Semantics and limitations

- Extracted fields are returned as an `i64` carrying the selected bit pattern; a full-width field may therefore be negative.
- Invalid field ranges return the signed minimum sentinel. Since that is also a valid 64-bit bit pattern, callers needing unambiguous error handling should validate ranges before calling.
- These are arithmetic fallback routines, not native CPU bitwise operator lowering.
- The active parser, type checker, and built-in integer comparison behavior are unchanged.

## Verification

- `make test`: PASS
- `make test-native`: PASS
- Linux x86-64
- Windows/MSYS2: not verified
- Active C bootstrap source: unchanged
