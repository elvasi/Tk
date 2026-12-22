# Tk v0.9.12 — Controlled Performance Baseline

## Changes

- Added `make benchmark-target` for the same integer recurrence kernel at 10M, 100M and 500M iterations.
- Added one unrecorded warm-up run for each executable.
- Added five repeated rounds in a fixed order, with correctness checks on every run.
- Added an explicit checksum assertion to the 10M workload.
- Updated `project/status.tks` to report v0.9.12 and the benchmark milestone.

## Important limitations

This release improves benchmark reliability; it does not claim a runtime speedup. The compiler backend remains the v0.7 C bootstrap and emits temporary C compiled by `cc -O2`. The Tk-only feature-development constraint is preserved: no new C compiler or runtime features were added.

The requested example timings are not internally consistent for one identical kernel: 100M cannot take less total time than 10M under comparable conditions. The 10M value 0.0894 s corresponds to 8.94 ms per million, not 0.94 ms.

## Run on Windows/MSYS2 UCRT64

```sh
make clean
make
make benchmark-target
```

Keep the laptop plugged in, select one Windows power mode, close heavy background applications, and do not change settings between rounds. Record the elapsed seconds for all 15 runs. Compare medians, not a single fastest result.
