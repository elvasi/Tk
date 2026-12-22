# Tk v0.9.51 development changelog

## Signed 64-bit bit-operation completion

Added pure-Tk arithmetic implementations for:

- 64-bit left shift across the low/high 32-bit limbs.
- 64-bit logical right shift (zero fill).
- 64-bit arithmetic right shift (sign extension).
- 64-bit rotate-left and rotate-right with normalized counts.
- Forward and reverse set-bit scans.
- Population-count parity.
- Full 64-bit bit reversal.

## Verification

- Added boundary checks at shifts 0, 31, 32, 63 and invalid counts.
- Added sign-bit and negative-value checks for logical vs arithmetic right shift.
- Added exhaustive one-hot tests for all 64 bit positions covering shifts, rotations, scans, and reversal.
- `make test`: PASS on Linux x86-64.
- `make test-native`: PASS on Linux x86-64; the generated `.tke` ran successfully.

## Limitations

- Operations are pure Tk arithmetic fallback routines, not hardware bitwise instructions.
- Active bootstrap parser/evaluator still does not expose native bitwise operators.
- Active native build path still uses generated C and a host C compiler.
- Windows/MSYS2 verification remains outstanding.
