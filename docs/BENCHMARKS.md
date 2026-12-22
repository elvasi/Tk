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
