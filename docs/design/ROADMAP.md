# Tk engineering roadmap after v0.7

This roadmap separates language design from implemented compiler behavior.

## v0.8 — canonical language design

- Freeze one canonical spelling per operation.
- Define the compact core keyword set and naming rules.
- Define type names and standard-library namespace conventions.
- Specify migration from v0.7 (`return` -> `ret`, `print` -> `out`).
- Define benchmark methodology and resource metrics.
- Do not mark syntax implemented until parser, type checker, runtime/native backend and tests all support it.

## v0.9 — core data and control flow

- Arrays/slices and iteration.
- `for`, `in`, `break`, `continue`.
- Structs and enums.
- Pattern matching with exhaustiveness checks.
- Module resolution and deterministic builds.

## v1.0 — memory and safety

- Explicit ownership/lifetime model.
- Safe references and bounds checking.
- Deterministic cleanup and allocator interfaces.
- `opt<T>` and `res<T,E>` with defined propagation rules.
- Unsafe operations isolated and auditable.

## v1.x — Tk-owned compiler

- Specify a stable typed IR.
- Build compiler modules in Tk as soon as the language can express them.
- Replace bootstrap components incrementally with Tk implementations.
- Implement target-specific native code generation and linking without a permanent C/GCC source-generation stage.
- Keep the bootstrap only as long as needed to build and verify the self-hosted compiler.

## v2.x — hardware and AI

- Native threads, atomics and synchronization with a defined memory model.
- CPU SIMD and profiling.
- GPU compute backends with explicit transfer and synchronization costs.
- Tensor and autodiff libraries, inference and training APIs.
- AI-facing project summaries, typed diagnostics, AST/IR access and token-efficiency benchmarks.

## Release gate

A feature is implemented only when it has:

1. Grammar and syntax documentation.
2. Type and semantic rules.
3. Interpreter behavior where applicable.
4. Native backend behavior where applicable.
5. Positive and negative tests.
6. Diagnostics for invalid use.
7. A benchmark when performance is a stated benefit.

## v0.8.1 delivered implementation slice

The first standard-library slice is `stdlib/math.tk`, authored in Tk. Its
integer operations are tested through interpreter execution and native `.tke`
compilation. The next implementation gate is independent module resolution
and linking, so a project can use `use math` without copying source code.


## Scripting support milestone

Before module linking and advanced runtime work, implement a small but real
script mode: top-level statements, source-order execution, command-line args,
exit codes and source-located errors. Reuse the same parser/type system and
standard library as app mode. Then add safe `fs`/`path`/`text` automation APIs,
followed by process/network APIs with explicit capabilities. Bytecode caching
and JIT are later optimizations and must be justified by cold/warm-start and
peak-memory benchmarks. Full details: `Scripting model design` in
`Scripting_MODEL.md` (filename: `SCRIPTING_MODEL.md`).

