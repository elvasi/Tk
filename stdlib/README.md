# Tk standard library

The standard library is being built in Tk source (`.tk`). Keep each module
small, deterministic and independently testable. Public functions use one
canonical name; do not add aliases that perform the same operation.

## Current source modules

- `math.tk`: signed 64-bit integer helpers.

## Current limitation

The bootstrap compiler currently skips `use` declarations and cannot resolve
separate modules. Until module loading and linking are implemented, tests
include the relevant source functions directly. This duplication is a
temporary test arrangement, not the intended module architecture.

- `geom.tk`: bounded integer geometry helpers for rectangles, half-open point
  containment, overlap/intersection, interpolation, grid positions and aspect
  ratios. Inputs must pass `geom_valid`; see the module comments for the
  supported integer domain and invalid-input behavior.
- `bitops.tk`: portable unsigned 32-bit bit operations implemented entirely in
  Tk arithmetic. It provides bitwise combinations, shifts, bit tests and
  mutation, population count, bit-field extraction/replacement, rotations, bit scans,
  parity and bit reversal. It also exposes signed 64-bit AND/OR/XOR/NOT, bit tests, population count and set/clear/toggle via two 32-bit limbs. This is a
  correctness-oriented fallback; native operator lowering is not implemented.
