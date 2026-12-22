# Tk v0.8.2 — Tk-written standard-library expansion

## Added

- `i64_sign`: returns -1, 0 or 1.
- `i64_is_zero`, `i64_is_positive`, `i64_is_negative`.
- `i64_is_multiple`: returns false for a zero divisor.
- `i64_is_prime`: trial-division primality test. The loop condition uses
  `divisor <= value / divisor` rather than `divisor * divisor <= value` to
  avoid overflow in the condition.
- Expanded interpreter and native tests for negative, zero, positive,
  multiple, zero-divisor, prime and composite inputs.
- Added `bench/prime_count.tk`, a deterministic workload with expected result
  1,229 primes in the inclusive range 2..10,000.

## Verification

- `make test`: passed in the Linux build environment.
- `make test-native`: passed in the Linux build environment.
- Native prime-count benchmark: expected output is `Prime count: 1229`.

## Limitations

- The compiler still reports bootstrap version 0.7.0 and is implemented in C.
- The new standard-library functions are Tk source; no C compiler features
  were added for this release.
- The library is not separately importable yet because `use` does not load
  modules. The test/benchmark sources contain the functions they exercise.
- No new GPU, allocator, module loader, optimizer or direct native code
  generator is claimed in this release.
