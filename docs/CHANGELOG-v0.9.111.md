# Tk v0.9.111 — bug/trash audit fixes

Audit method: GCC/Clang extra warnings, AddressSanitizer + UndefinedBehaviorSanitizer runs, 600 mutated/random parser fuzz cases (no crashes, hangs, or sanitizer reports), and interpreter-vs-native differential programs.

Fixed:

- `brk` / `cnt` outside a loop are now type errors instead of being silently ignored by the interpreter and failing the native C compile.
- Duplicate function parameters are rejected.
- Defining a function named `out`, `print`, `len`, or `push` is rejected as a reserved builtin name.
- `main` signature is validated in both paths: no parameters, returns `int` or `void`; native void `main()` now builds and exits 0.
- Void values can no longer be stored, assigned, printed, or compared.
- Array equality is rejected instead of returning a meaningless `true`; float remainder (`5.5 % 2.0`) is rejected with a clear type error.
- Native string concatenation now works (`"a" + "b"`), matching the interpreter.
- Native unary minus traps on `-INT64_MIN` instead of invoking C undefined behaviour.
- Native user identifiers are mangled (`tk_v_...`), so Tk variables named `int` or `printf` no longer break the generated C.
- Native calls go through a depth-checked wrapper matching the interpreter's 128-call limit, so infinite recursion errors cleanly instead of hanging or overflowing the stack.
- README changelog link pointed at the previous checkpoint; fixed.
- `docs/STATUS.md` was a stale pre-v0.9.104 history dump claiming arrays/file I/O/compact spellings did not exist; replaced with current status. History remains in `docs/HISTORY.md` and git.
- Regression coverage: `tests/audit_regressions.tk` (interpreter + native) and five `tests/invalid_*.tk` checks wired into `make test`.

Still known, not hidden:

- The C bootstrap leaks memory (LeakSanitizer reports small leaks on exit). Harmless for short-lived compiler runs, but it must be fixed or arena-allocated before the bootstrap is trusted for long-running use.
- `push` copies the whole array each time, so building large token arrays is quadratic.
- About 110 old files from the deep clean (old changelog/release/status docs, bench duplicates, `stdlib/compact.tk`, `stdlib/geom.tk`, `examples/calculator.tk`, `docs/GUI.md`) are removed in the cleaned local tree but still present on GitHub, because the GitHub connector deletes one file per approval. They are dead weight, not referenced by the current Makefile/README paths, and should be bulk-deleted from a laptop checkout in one commit.
- Windows/MSYS2 execution remains unverified; all audit results above are Linux.
