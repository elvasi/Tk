# Tk v0.9.71–v0.9.75 development notes

## v0.9.71 — Unsigned division fast paths
- Added fast paths for numerator < divisor, divisor == 1, and power-of-two divisors.
- Retained 128-step restoring division for all other cases.
- Added tests for 100/8, division by one, and a power-of-two divisor crossing the 64-bit word boundary.

## v0.9.72 — Unsigned saturating subtraction
- Added `tk_u128_sub_sat_part`; underflow clamps to zero, otherwise returns the exact difference.
- Added underflow and normal-result tests.

## v0.9.73 — Signed saturating addition
- Added `tk_i128_add_sat_part` with signed 128-bit overflow detection.
- Clamps positive overflow to 2^127-1 and negative overflow to -2^127.
- Added maximum and minimum boundary tests.

## v0.9.74 — Signed saturating subtraction
- Added `tk_i128_sub_sat_part` with signed overflow detection.
- Clamps to the signed 128-bit range and adds boundary tests.

## v0.9.75 — Limb-oriented bit counts
- Reworked population count and leading/trailing zero scans to iterate eight 16-bit limbs.
- Preserved the 0 and 128 sentinel behavior for all-zero inputs.
- Existing reference tests continue to validate results.

## Verification and limitations
- `make test`: PASS on Linux x86-64.
- `make test-native`: PASS on Linux x86-64.
- Windows/MSYS2: not tested in this environment.
- This is executable pure-Tk library code. It does not add native `u128`/`i128` compiler types, dynamic arrays, or compiler integration. The active compiler remains the C bootstrap and the native backend still invokes the host C compiler.
