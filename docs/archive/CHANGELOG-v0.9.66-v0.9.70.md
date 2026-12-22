# Tk v0.9.66–v0.9.70 development notes

This checkpoint expands the pure-Tk pair-based 128-bit arithmetic helper in `stdlib/u128.tk`. The representation remains `(high:i64, low:i64)` with eight exact 16-bit limbs for intermediate operations.

## v0.9.66 — Unsigned 128-bit division and remainder

- Added restoring division across all 128 numerator bits.
- Preserved the temporary 129th remainder bit when shifting, including divisors with bit 127 set.
- Added quotient/remainder selectors and explicit zero-divisor validation.
- Added boundary cases and eight deterministic reference-vector comparisons.

## v0.9.67 — Signed 128-bit division and remainder

- Added two's-complement negation and signed division/remainder over unsigned magnitudes.
- Quotients truncate toward zero; remainders retain the numerator's sign.
- Added explicit signed minimum divided by negative one overflow detection; the quotient wraps to the signed minimum bit pattern.
- Added sign-combination and deterministic reference-vector tests.

## v0.9.68 — 128-bit bit-count operations

- Added population count, count-trailing-zeros, count-leading-zeros and power-of-two detection.
- Zero input returns 128 for both leading/trailing zero counts.
- Added zero, single-bit, high-bit and all-ones boundary tests.

## v0.9.69 — Saturating unsigned addition

- Added a pair-returning saturating-add helper.
- Overflow saturates to the all-ones 128-bit value; non-overflow returns the exact sum.
- Added overflow and ordinary-result tests.

## v0.9.70 — Regression and release checkpoint

- Added deterministic signed and unsigned division reference vectors.
- Verified interpreter and native-executable test paths.
- Updated project status and documentation.

## Scope and limitations

All additions are executable Tk standard-library helpers. They do not add native `u128` or `i128` types, indexed arrays, dynamic storage, Tk-native file I/O, parser integration, or native operator lowering. The active compiler remains the C bootstrap and its `.tke` backend still emits temporary C and invokes the host C compiler. Windows/MSYS2 verification remains outstanding.
