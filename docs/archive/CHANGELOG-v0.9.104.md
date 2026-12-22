# Tk v0.9.104 — interpreter correctness

## Fixed

- Interpreter `&&` and `||` now short-circuit. A right-hand expression is skipped when the left operand already determines the result. This prevents unreachable runtime errors (such as division by zero) from executing.
- Interpreter relational comparisons between two non-floating values now compare signed 64-bit integers directly. Values that differ above 2^53 are no longer collapsed by conversion to `double`.

## Regression coverage

- Added `tests/interpreter_semantics_104.tk` covering values around 2^53, exact equality, and both short-circuit directions.
- Added the test to `make test` and `make test-native`.

## Release status

- The compiler remains the C11 bootstrap (reported as v0.7.0).
- Native `.tke` builds still generate temporary C and invoke `cc`.
- This release does not claim dynamic heap storage, an integrated self-hosted compiler, or standalone PE/ELF emission.
- GPL-3.0 `LICENSE` and `NOTICE` are carried forward unchanged.
