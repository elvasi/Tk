# Tk v0.9.105 — small correctness fixes

- Interpreter: `INT64_MIN / -1` and `INT64_MIN % -1` no longer crash the process (SIGFPE). They now report `TK-R001: integer overflow`, matching the native backend.
- Native backend: generated `tk_mod_i64` now also guards `LLONG_MIN % -1`, like `tk_div_i64` already did.
- Interpreter output: a runtime error no longer prints `void` to stdout.
- Type checker: duplicate function definitions are now rejected with `TK-T001: duplicate function` instead of silently using the first definition.
- `src/tk.c` now carries the copyright and GPL-3.0 header.
- Regression coverage: `tests/interpreter_overflow_105.tk`; full `make test` passes.

Known remaining issues are tracked in `docs/BUG-REPORT-v0.9.104.md` (missing-return check, oversized integer literals, unknown string escapes, UTF-8 BOM, float literal overflow, signed overflow semantics).
