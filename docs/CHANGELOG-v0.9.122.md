# Tk v0.9.122 — type checker stage 3: literal types

The Tk-written type checker now checks type families
(int / float / bol / str / v0d):

- A literal return must match the function's declared return family;
  void functions may not return a value.
- A literal variable initialiser must match the declared type family.

Samples `ret "no"` in an i32 function and `let x:bol=42` are rejected;
parser, scanner, checker itself and hello still check clean.

Call lookup was optimised to a precomputed defined-names table after the
interpreter ran out of memory on the naive per-call scan — capacity-aware
arrays and bootstrap leaks remain known debt.

Next: expression types beyond literals, then code generation.
