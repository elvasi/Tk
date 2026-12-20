# Tk v0.9.38

## Expanded pure-Tk bit operations

Extended `stdlib/bitops.tk` with:

- `tk_bit_rotate_left` and `tk_bit_rotate_right` (rotation counts normalized modulo 32, including negative counts)
- `tk_bit_scan_forward` and `tk_bit_scan_reverse` (return -1 for zero)
- `tk_bit_parity`
- `tk_bit_reverse` (reverse all 32 bit positions)

Added a regression loop that checks every one-hot bit position from 0 through 31 for population count, bit testing, clearing, toggling, field replacement/extraction and shift round trips.

All operations retain unsigned 32-bit semantics. This is executable pure Tk code using arithmetic; it does not imply native bitwise instruction generation. Native bitwise syntax remains blocked on the active compiler's parser/evaluator/backend integration.

## Verification

Run `make test` and `make test-native`. The latter builds and executes `stdlib/bitops.tk` as a standalone host `.tke` using the current temporary C/GCC backend. Windows/MSYS2 remains unverified unless separately run there.
