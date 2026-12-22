# Tk benchmarks — first measured proof (2026-12-21)

Machine: this Linux VM. Programs in `benchmarks/`.
No Ruby/Rust available here yet; Python 3 and C (cc -O2) only.

## Runtime

| Program | Tk native | C -O2 | Python 3 |
|---|---|---|---|
| sum 0..100M loop | 0.184s | 0.002s (loop optimised away) | 12.218s |
| fib(32) recursive | 0.040s | 0.009s | 0.504s |

Tk native is ~66x faster than Python on the loop and ~13x on fib,
and ~4x slower than optimised C on fib. The C sum number is not a
fair loop comparison (compiler closed-form optimised it).

## Token / size count (tiny programs)

| Program | Tk tokens | Python tokens | Tk chars | Python chars | C chars |
|---|---|---|---|---|---|
| sum | 35 | 18 | 94 | 61 | 104 |
| fib | 51 | 34 | 101 | 77 | 127 |

Honest result: on tiny programs Tk uses MORE tokens than Python
(fn/main/type annotations cost), but fewer characters than C.
The token-saving claim is NOT proven yet. It needs larger,
realistic programs and compact-spelling variants to test fairly.

## Next benchmark work
- Larger programs (parser-like, file processing)
- Ruby and Rust comparisons when available
- Memory use measurement
- Compact vs long spelling token counts


## Compile speed (2026-12-22, measured)
- Tk compile hello: 0.003s
- cc compile hello C: 0.084s
- Python startup print: 0.053s
- Tk check compiler/driver.tk: 0.507s (was 44s before scanner length caching)
- Tk self-compile (~9,200 lines): 1.511s, bootstrap byte-identical

## Speed pass (2026-12-22 evening, measured, same VM)

Profile first: self-compile was emit-bound (about 4.0s of 5.6s in a
phase-instrumented build). Call counters showed 622k `ng_is`, 215k
`ng_text`, 616k `ng_byte` and 150k `ng_var_type` calls, with struct
field access asking `ng_field_type` six times per access.

Changes: field/var-type lookups deduplicated and cached, token text
cached by position, allocation-free blob lookup (`scan_blob_has`),
byte emission inlined, and power-of-two `/` and `%` strength-reduced
to sign-correct shifts in native codegen (truncating semantics kept,
verified against the old compiler and the interpreter, including
negative operands; see `examples/divmod.tk`).

Interleaved medians, old vs new compiler on the same input (the VM
speed drifts, so interleaving matters more than absolute numbers):

| Workload | Before | After | Change |
|---|---|---|---|
| Self-compile `compiler/driver.tk` | 5.093s | 3.136s | -38% |
| `tk check compiler/driver.tk` | 1.028s | 1.008s | about -2% |
| `bench/cpu_loop.tk` 10M iterations | 0.243s | 0.237s | about the same |
| 50M loop with `%65536` and `/256` | 2.458s | 1.337s | -46% |

Honest limits: the general runtime loop did not get faster (its
modulus is not a power of two, and overflow traps stay). Check only
moved slightly. Bootstrap stays byte-identical; suites 70/76 pass;
`tk suite` 65 pass including the new divmod example.
