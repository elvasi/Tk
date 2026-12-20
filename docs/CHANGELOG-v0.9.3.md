# Tk v0.9.3 — Performance and Safety Baseline

## Added

- Expanded the CPU benchmark suite with 100M and 500M integer recurrence tests.
- Added prime-count workloads up to 1,000,000, with expected result 78,498.
- Added function-path, state-dependent branch, and bounded recursive-call tests.
- Added `make benchmark`, `make benchmark-repeat`, and `make benchmark-build` workflows.
- Added a reusable benchmark report template and Windows RAM/SSD/GPU observation instructions.
- Expanded `stdlib/geom.tk` with validated input bounds and rectangle intersection helpers.
- Expanded geometry regression tests for invalid input bounds and large-but-safe arithmetic.
- Added pure boolean truth-table regression tests in interpreter and native execution.

## Safety contract

Geometry inputs are limited to [-1,000,000,000, 1,000,000,000] to keep all
intermediate operations within signed 64-bit range. Callers should validate
inputs with `geom_valid` before using the helpers. Integer functions use `-1`
as an invalid-input sentinel; because `-1` can also be a legitimate result,
that sentinel must not replace input validation.

## Not implemented

- No new C compiler implementation or C backend feature was added.
- No arrays, maps, allocator, heap profiler, filesystem API, module loader,
  multithreading API, GPU compute backend, or self-hosted compiler.
- No direct Tk-owned machine-code generator.
- No fix to the bootstrap's non-short-circuit `&&` / `||` evaluation issue;
  the boolean tests cover pure truth-table values only. Avoid relying on
  side-effect short-circuit behavior until the Tk-written evaluator implements
  and tests it.
- The compiler still reports bootstrap v0.7.0 and native builds still use
  temporary C generation plus the host C compiler.
