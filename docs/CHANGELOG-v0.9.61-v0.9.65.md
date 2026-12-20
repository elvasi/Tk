# Tk v0.9.61–v0.9.65 development notes

## v0.9.61 — 128-bit pair representation
- Added `stdlib/u128.tk` with an unsigned 128-bit pair representation: high and low 64-bit words.
- Added exact extraction of eight 16-bit limbs and unsigned lexicographic comparison.

## v0.9.62 — carry/borrow arithmetic
- Added modulo-2^128 addition and subtraction.
- Exposed carry-out and unsigned underflow queries separately.

## v0.9.63 — cross-word shifts
- Added logical left and right shifts for counts 0–127.
- Added boundary checks around 16-, 64-, and 128-bit transitions.

## v0.9.64 — indexed bit operations
- Added bit testing and setting for positions 0–127.
- Invalid bit indices are rejected without modifying the input.

## v0.9.65 — 128-bit multiplication
- Added low-128-bit multiplication using eight base-65536 limbs.
- Added carry, underflow, shift-boundary, high-word, and cross-word multiplication regression cases.
- Integrated the module into `make test` and `make test-native`.

## Scope and limitations
- The implementation is executable pure Tk code and is tested as a standalone module.
- It does not add a native `u128` type, compiler-level arrays/indexing, dynamic storage, or native bitwise lowering.
- The active compiler remains the legacy C bootstrap; the native executable path still uses generated C and the host C compiler.
