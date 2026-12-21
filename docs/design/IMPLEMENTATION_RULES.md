# Tk Implementation Rules

1. New language and standard-library behavior is authored in `.tk` files.
2. Do not add new C, C++, Rust, Python or other-language implementations of Tk features.
3. The existing C bootstrap is legacy infrastructure only. It may run existing Tk code during transition, but every dependency must have a Tk replacement milestone.
4. Do not claim self-hosting until a Tk-written compiler builds itself reproducibly.
5. Do not label a specification, reserved keyword or example as an implemented feature.
6. Keep source syntax compact, canonical and collision-free; do not introduce multiple aliases for one operation without a compatibility reason.
7. Prefer explicit error results, checked arithmetic, deterministic resource cleanup and capability-gated side effects.
8. Every feature needs tests, diagnostics, documentation and interpreter/native parity before release.
9. Measure compile time, startup, throughput, peak memory, executable size and disk I/O independently.
10. Keep target-specific code behind Tk-owned platform modules and backends.

## Current v0.9.2 truth

- The current compiler source is still `src/tk.c`, version 0.7.0.
- The current native backend still uses the C/GCC toolchain.
- The language does not yet have general arrays, maps, file APIs, module loading, a GUI toolkit, web framework, GPU runtime or OS kernel APIs.
- `stdlib/geom.tk` is real Tk source using the currently supported subset. It provides integer rectangle, hit-test, interpolation, grid and aspect-ratio helpers.
- The platform architecture document is a design contract, not an implementation claim.

