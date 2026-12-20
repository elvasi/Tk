# Tk v0.9.3 — Performance and Safety Baseline

This package improves the source-level test coverage and the integer geometry
library while preserving the existing Tk v0.7-compatible syntax.

## Build and regression tests

```sh
make
make test
make test-native
```

## Performance commands

```sh
make benchmark
make benchmark-repeat
make benchmark-build
```

On Windows/MSYS2, follow `bench/README.md` for machine details, peak RAM
sampling, system-wide disk counters and GPU activity observation.

## Verification status

The release-build environment completed `make test`, `make test-native`, the
100M/500M recurrence tests, the 1M prime-count test, the state-dependent branch
test, and the recursive-call test successfully. Windows/MSYS2 verification of
this package is still required.

## Bootstrap status

The compiler is still the legacy C11 bootstrap `0.7.0`; its native `.tke`
backend still emits C and calls the host C compiler. New library/test behavior
in this release is authored in `.tk`. This release does not claim self-hosting,
Tk-owned native code generation, GPU compute, heap allocation, or file I/O.
