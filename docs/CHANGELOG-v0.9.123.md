# Tk v0.9.123 — type checker stage 4: expression types

The Tk-written type checker now checks expressions between literals:

- `1 + "a"`, `"a" - "b"`, `true + 1`, `1 && true` are type errors.
- String concatenation and equality, numeric arithmetic and
  comparisons, and boolean logic remain valid.
- `if 1 { ... }` / `whl 1 { ... }` conditions are type errors.

Parser, scanner, checker itself and hello still check clean in both
interpreter and native paths.

Next: variable/parameter expression types, then code generation.
