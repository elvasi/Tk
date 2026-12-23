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

## Speed pass 2 (2026-12-22 night, measured, same VM)

Profile after the first speed pass: emit was still the hot path.
Every short fixed byte sequence went through `ng_bytes(g,[...])`,
which allocates an array literal, then loops pushing bytes. Short
sequences (up to 8 bytes, 113 sites) now use `ng_b1`..`ng_b8`
helpers that push the same bytes with no allocation, and jump
opcodes use `ng_jump1`/`ng_jump2` instead of one/two-element array
literals (99 sites). Emitted bytes were verified identical for
that step alone.

Runtime loop optimisation: a constant right-hand side now uses
immediate-form instructions (`add`/`sub`/`imul`/`cmp rax,imm32`)
instead of push/mov/pop, so `i=i+1`, `x*48271` and `i<10000000`
compile tighter. Overflow traps stay on add/sub/mul (verified:
`max_i64+1` and a large `x*4` still trap). Precedence is guarded:
a following `* / % [ . (` (and `+ -` after a comparison) keeps the
generic path. See `examples/const_ops.tk`.

Interleaved medians, old vs new compiler, same input (alternating
order for self-compile; the VM speed drifts):

| Workload | Before | After | Change |
|---|---|---|---|
| Self-compile `compiler/driver.tk` | 3.293s | 2.956s | -10% |
| `tk check compiler/driver.tk` | 1.049s | 0.849s | -19% |
| `bench/cpu_loop.tk` 10M iterations | 0.240s | 0.216s | -10% |

The compiler binary also shrank from 647,825 to 610,062 bytes.
Bootstrap stays byte-identical; suites 70/76 pass; `tk suite` 66
pass; tk-interp differential 32 match 0 diff; ARM64, socket and
fuzz tests pass. Honest limits: division by a non-power-of-two
constant still uses `idiv`, and long byte sequences (runtime
routines, emitted once) still use array literals.

## Speed pass 3: interpreter function cache (2026-12-22 night)

Profile: `tk interp` on a call-heavy script importing three stdlib
modules (collections, json, text) and calling a user function
20,000 times took about 4.7-11.5s wall on this VM. The interpreter
scanned every token to find the function definition on every call.

Fix: `interpret_mode` now caches function definition positions
once (`fn_names`/`fn_at` in the Eval state); `e_call` looks the
name up in that cache. Same program, same output
(1799947493), interleaved runs: old 6.734s / 4.654s, new
0.339s / 0.332s wall — roughly 17x on this workload. Native
self-compile and `tk check` were re-measured interleaved against
the previous compiler on the current source: check about the same
(0.359s vs 0.354s median), self-compile slightly slower with the
larger compiler (1.626s vs 1.738s median). Honest limit: the
interpreter still re-scans for struct field definitions and
variable names; those are the next profile targets.

## Collections sort (22 December 2026)

Reverse-sorted 1,000 integers, same VM: interpreter `list_sort` selection sort 12.558s -> bottom-up merge sort 2.706s (about 4.6x); native output identical (1, 1000, sum 500500). Interpreter allocation is still the main cost; no per-object free yet.

## Windows laptop (2026-12-24, measured by elvasi)

🟢 Laptop-verified on elvasi's Windows machine in
`C:\Users\X\Desktop\Tk-main`, timed with PowerShell
`Measure-Command` (single runs, process start included). Outputs
were verified separately in the same session, so these are correct
results, not just fast ones:

| Workload | Result | Time |
|---|---|---|
| `fib.exe` recursive fib(30) | 832040 | 65 ms |
| `loop.exe` sum 0..100M | 4999999950000000 | 118 ms |
| `tk.exe build fib.tk fib.exe` compile | `Tk driver: wrote fib.exe` | 50 ms |

Binary sizes from the same folder: `hello.exe` 8,192 bytes,
`fib.exe` 9,216 bytes, `tk.exe` (the whole Tk-written compiler)
879,616 bytes.

Honest limits: single runs on one laptop, no comparison language
measured on that machine yet, and PowerShell timing includes
process start. Winsock on Windows is still 🟨 unrun.
