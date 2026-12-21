# Tk performance and resource-efficiency design

**Status: engineering targets and architecture; not a claim that these optimizations already exist.**

Tk must be fast while avoiding waste. It should not maximize CPU/GPU usage when a task does not need it. The compiler and runtime should minimize work, memory traffic, disk traffic and startup overhead.

## Measure separate costs

Every benchmark report should record:

- Compiler wall time and peak RAM.
- Build-cache size and bytes read/written where measurable.
- Executable size.
- Process startup time, measured separately from workload time.
- Workload execution time and checksum/output correctness.
- Peak resident RAM and allocation count/bytes where instrumentation exists.
- CPU utilization and thread count.
- GPU initialization, transfer and kernel time separately for GPU tests.

Use repeated runs, report median and range, keep the same machine/power mode, and verify outputs. Do not compare unlike workloads or infer speed from one run. The existing 100-million-iteration Tk test is a baseline, not proof of superiority over another compiler.

## Compiler architecture target

```text
.tk source
  -> lexer/parser
  -> semantic and type analysis
  -> typed Tk IR
  -> optimization passes
  -> target-specific native code generation
  -> linker/package step
  -> .tke (or target-native artifact)
```

The final compiler should own its language semantics and native code generation. The current v0.7 implementation is still a C11 bootstrap and invokes a host C compiler for `.tke`; this is a temporary limitation, not the desired architecture. The self-hosted compiler must progressively replace this bootstrap.

## CPU optimization priorities

1. Typed, explicit intermediate representation with source locations.
2. Constant folding and compile-time evaluation for pure expressions.
3. Dead-code and unreachable-branch elimination.
4. Bounds and overflow checks that can be proven redundant removed safely.
5. Loop-invariant code motion and strength reduction where semantics permit.
6. Inlining based on measured benefit and code-size limits.
7. Register allocation and instruction selection for each CPU target.
8. SIMD/vectorization for suitable data-parallel code.
9. Link-time optimization and dead-section stripping.
10. Low-overhead runtime and fast process startup.

Correctness and defined behavior take priority over unsafe transformations.

## RAM priorities

- Prefer stack storage for bounded, short-lived values.
- Use deterministic lifetimes and automatic cleanup in safe application code.
- Provide explicit allocators/arenas for system code and workloads with known lifetimes.
- Avoid hidden copies; use borrowing/views where lifetime rules can prove safety.
- Use compact object and collection layouts.
- Reuse buffers when doing so does not retain excessive memory.
- Keep runtime metadata small and avoid mandatory garbage-collector overhead for every program.
- Provide bounds-checked safe defaults and explicit unsafe escape hatches for low-level code.

## SSD and build-cache priorities

- Incremental compilation: rebuild only changed modules and dependents.
- Content-addressed cache entries with deterministic invalidation.
- Avoid rewriting unchanged outputs.
- Keep temporary intermediates in a controlled build directory and clean them predictably.
- Strip debug data in release builds; preserve source maps/symbols in debug builds.
- Avoid excessive logging and tiny synchronous writes.
- Do not persist caches that cost more to read/write than they save in compilation time.

## GPU and parallel execution

- CPU remains the baseline and fallback.
- GPU execution is opt-in or selected only when the compiler/runtime can justify the transfer and launch overhead.
- Keep data resident on the GPU across multiple operations where possible.
- Expose transfer, allocation and kernel-launch costs to profiling tools.
- Support CPU SIMD and multithreading even when no GPU exists.
- Define race-free memory and synchronization semantics before exposing parallel constructs.
- Provide target backends only when their correctness and availability are tested.

## Performance targets

The first milestone is reliable measurement, not an arbitrary speed promise. Track:

- Tiny-program startup: target range to be established on Windows and Linux.
- Compiler cold/warm build time.
- Peak RAM for compiler and small applications.
- Executable size for a minimal program.
- CPU throughput on integer, floating-point, branch, memory and function-call tests.
- GPU speedup including data-transfer overhead.

A target such as 0.1–1 ms startup may be plausible for some small programs and systems, but it must be measured. A claim that an arbitrary program completes in 0.1 ns is not physically meaningful; constant folding can eliminate specific compile-time work, not arbitrary input-dependent computation.

## v0.9.3 benchmark suite

The v0.9.3 source package adds deterministic Tk workloads for 10M/100M/500M
integer recurrence loops, prime counting up to 1M, a function-path workload,
a state-dependent branch workload, and bounded recursive calls. Every
workload checks a known result. Use `make benchmark`, `make benchmark-repeat`
and `make benchmark-build`; details and Windows RAM/SSD/GPU observation
commands are in `bench/README.md`.

The benchmark is intentionally split by workload. A fixed-input loop whose
result can be derived algebraically may be optimized away by the host native
compiler, so benchmark inputs must remain data-dependent and every workload
must validate a checksum. The function-path benchmark may be inlined by the
optimizer and therefore does not promise to measure one machine call per Tk
call.

The v0.9.3 geometry library also defines a bounded integer input domain of
[-1,000,000,000, 1,000,000,000]. Within that domain its intermediate sums and
products remain inside signed 64-bit range. Call `geom_valid` to validate
inputs before using helpers. The `-1` invalid-input sentinel can also be a
legitimate mathematical result, so callers must validate inputs separately.

Still unavailable as Tk-native measurements: heap allocation/array scaling,
Tk filesystem throughput, GPU compute, and self-hosted compiler performance.
Windows PowerShell and NVIDIA tools can observe OS-level resource activity,
but they do not create missing Tk runtime facilities. The current native
backend remains a C/GCC bootstrap, so `.tke` timings do not demonstrate a
Tk-owned code generator.

