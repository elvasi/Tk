# Tk v0.8.1 — Core Library Preview

## Added
- `stdlib/math.tk`: Tk-authored i64 helpers for absolute value, minimum,
  maximum, clamping, parity and greatest common divisor.
- `tests/math_stdlib.tk`: executable regression coverage for the helpers.
- `make test` now runs the math library tests in the interpreter.
- `make test-native` now compiles and executes the math test as `.tke`.

## Verified in this build environment
- Existing `make test` suite passes.
- Existing `make test-native` suite passes.
- Math library test passes in interpreter mode.
- Math library test compiles to a native executable and prints
  `Tk stdlib math: PASS`.

## Limitations
- Compiler still reports v0.7.0 and uses the temporary C/GCC bootstrap.
- `use` does not load modules; functions must currently be copied into a
  program until module linking exists.
- `i64_abs` and `i64_gcd` do not accept INT64_MIN.
- No new parser syntax, native code generator, GPU backend or memory manager
  is included in this preview.
