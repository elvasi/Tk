# Tk v0.9.43

## Integer-only bitwise type rules

Updated the Tk-written operator typing rules to version 2. Binary `&`, `|`, `^`, `<<`, and `>>` now accept only the model's `i64` type ID and return `i64`. Unary `~` accepts only `i64` and returns `i64`. Float, string and boolean operands are rejected for these operations. Existing arithmetic, comparison, equality, logical and exact-assignment rules remain unchanged.

Regression tests cover every new operator and reject non-integer operands.

## Boundary

These are executable Tk-written semantic rules, not integration into the active bootstrap type checker. The active compiler still does not parse these operators as bitwise expressions.
