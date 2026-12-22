# Tk v0.8.3 — integer square-root utilities

## Added

- `i64_sqrt`: floor square root for nonnegative signed 64-bit inputs; returns
  -1 for negative inputs.
- `i64_is_square`: exact square predicate, rejecting negative values.
- Tests for zero, one, exact squares, non-squares, negative values and
  floor-square-root behavior.

The square-root search uses division rather than `mid * mid` in its loop
condition, avoiding overflow while testing large candidates.

## Limits

The compiler is still the v0.7.0 C11 bootstrap. These functions are Tk source;
this release adds no new compiler grammar or backend feature. Module loading,
`ret`, arrays, GPU support and Tk-owned native code generation remain
unimplemented.

## Additional finding

An edge-case test exposed eager evaluation of the right-hand side of `||` in
the current bootstrap interpreter. The library implementation was rewritten
to avoid depending on short-circuit behavior. This is recorded as a compiler
semantic issue; the current release does not claim to fix it.
