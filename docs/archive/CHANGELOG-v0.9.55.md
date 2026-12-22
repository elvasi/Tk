# Tk v0.9.55 development changelog

## 64-bit bit-range operations

Added pure-Tk operations built on the canonical `tk_i64_bit_mask` helper:

- `tk_i64_bit_set_range(value, start, width)` sets every bit in the checked range.
- `tk_i64_bit_clear_range(value, start, width)` clears every bit in the checked range.
- `tk_i64_bit_toggle_range(value, start, width)` toggles every bit in the checked range.
- `tk_i64_bit_range_any(value, start, width)` tests whether any selected bit is set.
- `tk_i64_bit_range_all(value, start, width)` tests whether all selected bits are set.

Regression tests cover cross-limb mutation, the sign bit, full-width queries, all-zero/all-one inputs, and invalid empty ranges. The helper uses a sentinel for invalid mutation ranges; range-query functions return false for invalid ranges.

## Verification

- `make test`: PASS
- `make test-native`: PASS
- Linux x86-64; Windows/MSYS2 not verified
- Active C bootstrap source unchanged
