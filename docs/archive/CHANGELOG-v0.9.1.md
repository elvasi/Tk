# Tk v0.9.1 — Core infrastructure specification

This is a specification and benchmark-baseline milestone. It does not claim
that the proposed runtime APIs are already implemented.

Added:
- Core runtime contract for strings, bytes, dynamic arrays, maps, file APIs,
  module resolution, and Tk-written compiler foundations.
- Explicit bootstrap exit plan with measurable self-hosting gates.
- Benchmark instructions and a future benchmark matrix.
- `benchmark-core` target for the workloads supported by the current compiler.

Unchanged:
- The compiler remains the v0.7.0 C11 bootstrap.
- The native backend still uses the temporary C/GCC route.
- No dynamic arrays, byte buffers, maps, file APIs, or module loader are
  activated in the language by this release.
