# Tk v0.9.121 — type checker stage 2: scopes and calls

The Tk-written type checker now also checks:

- No duplicate variables in one function.
- Every call resolves to a defined function, a forward declaration, a
  builtin (`out`, `print`, `len`, `push`, `fs.*`, `str.*`), an enum
  variant, or a function from a `use`-imported module (imports are
  followed recursively, in Tk).

Proof: parser, scanner, the checker itself and hello check with zero
errors; duplicate-variable and unknown-call samples are rejected.
Suites pass in interpreter and native paths.

Next: expression types and return-type checking, then code generation.
