# Tk v0.9.40

## Complete signed 64-bit bitset mutation

Added pure-Tk functions:

- `tk_i64_bit_set`
- `tk_i64_bit_clear`
- `tk_i64_bit_toggle`

They operate across all 64 positions by constructing a mask in the appropriate 32-bit limb and applying the existing 64-bit bitwise helpers. Invalid indices are no-ops (the original value is returned), unlike the 32-bit unsigned helper family whose invalid mutation calls return -1. This difference is explicit and tested.

Added a 64-iteration one-hot regression loop covering every bit position for count, test, clear and toggle. Boundary tests cover bit 0, bit 31, bit 32, bit 63 and invalid bit 64.

## Verification

Run `make test` and `make test-native`. This release remains a pure-Tk arithmetic implementation; native bitwise operator parsing and CPU instruction lowering are still pending.
