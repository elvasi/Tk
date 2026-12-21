# Tk v0.9.141 — Bugs, errors, warnings

- Native array bounds checks: index load/store (including field
  arrays) now trap with
  `Tk runtime error: array index out of bounds`, exit 1, instead of
  segfaulting. Negative indexes trap too (unsigned compare).
- C bootstrap warnings: missing `cap` initializers fixed
  (5 warnings gone; 2 misleading-indentation notes remain).
- ASan+UBSan build runs all examples clean.
- Differential fuzz: 60 random programs, interpreter vs Tk-compiled
  ELF outputs identical.
- Bootstrap byte-identical, suites pass.
