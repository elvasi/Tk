# Tk v0.9.112 — for loops and stale-note cleanup

- Implemented `for` loops in parser, type checker, interpreter, and native backend:
  - `for i in 0..10 { ... }` half-open range
  - `for i in 0..=10 step 2 { ... }` inclusive range with step
  - negative steps, e.g. `for i in 10..0 step -3`
  - `for x in xs { ... }` over integer arrays
  - loop variables are immutable; `brk`/`cnt` work; step zero is a runtime error; range bounds/step are evaluated once; inclusive loops at `INT64_MAX` do not overflow on the final increment.
- Lexer gained `..` / `..=` tokens; the Tk-written scanner classifies them as operators.
- `for` and `in` are now marked active in the Tk-generated keyword registry.
- Added `tests/for_loops.tk` and `examples/for_loops.tk`, wired into both test suites.
- Removed stale notes that contradicted the present: rewrote `docs/AI_GUIDE.md` (was v0.2, claimed no loops/arrays/type checking/native), `docs/KEYWORDS.md`, `docs/SELF_HOSTING_PROGRESS.md`, and `docs/HISTORY.md` (now a short index; full history is in git/changelogs); marked the v0.9.104 bug report RESOLVED; fixed native-backend doc claims about string concatenation and `for`.

Still not independent: the active compiler is the C11 bootstrap and `tk build` invokes host `cc`. Next independence steps are scanner line/column diagnostics, module loading, a Tk-written parser, capacity-aware array growth, and direct code generation.
