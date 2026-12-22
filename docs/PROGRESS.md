# Tk progress — v0.9.163

Legend: 🟢 full ready · 🟡 almost done · 🟠 skeleton / little progress ·
🔴 still needs a lot of work · 🔵 bugs, errors, warnings

| Part | State | Note |
|---|---|---|
| Scanner (Tk) | 🟢 | keywords, types, line:col errors |
| Parser + AST tree (Tk) | 🟢 | retained nodes, parent links |
| ELF writer (Tk) | 🟢 | executable, no assembler/linker |
| Native codegen (Tk) | 🟡 | almost full language; f64 stage 1 one-line printing, bounds checked |
| Modules | 🟡 | native loader works; no namespaces |
| Structs / enums / match | 🟡 | works; no methods, no equality |
| Arrays / strings / file I/O | 🟡 | works; capacity push, binary-safe bytes |
| Type checker (Tk) | 🟡 | stage 5; literal/variable expression typing, no full inference |
| Interpreter (Tk) | 🟡 | stage 3; structs/enums/match/modules/opt-res/generics/fs-str builtins; 19/19 examples match native; float/map array-fields fixed |
| Independence | 🟡 | driver parity run/check/tokens/ast/build; C = first build + reference interpreter only |
| Bootstrap test Tk compiles Tk | 🟢 | stage1 == stage2 byte-identical, make bootstrap |
| Generics | 🟠 | fn name<T> erased stage 1; no generic structs/monomorphisation |
| opt/res | 🟠 | some/none/ok/err + unwrap; no generic payload typing |
| Windows / Mac / phone | 🟠 | PE verified on laptop (clean build pending); Mach-O stage 1 unverified; ARM64 ELF stage 3 with functions/recursion, emulator-differential verified, not run on ARM yet; Android PIE (.apie) stage 2, app packaging pending |
| Benchmark proof | 🟠 | first numbers in docs/BENCHMARKS.md; 538 tokens vs Python 654, Go 906, Rust 864 on 9 realistic programs, tiktoken cl100k, bench/tokens/ (Go/Rust counted only) |
| Script mode | 🟢 | top-level code, inferred locals, compound assignment; examples/script.tk |
| Packages, REPL, tools | 🟡 | pkg check/build, REPL variables/clear; no registry yet |
| ARM64 target | 🟠 | stage 3: .arm ELF + .apie PIE, integer functions/calls/recursion, vars/expressions, if/whl/for, out int/string, unsupported rejected; emulator differential PASS, no ARM hardware/qemu yet |
| Own OS (unnamed) | 🟠 | boot stage 2 loader+kernel stub, disassembly verified, not emulator-booted |
| TkForge editor | 🟡 | highlighting/snippets/autocomplete/run/build + tk check diagnostics; headless tests PASS, no real VS Code GUI test yet |
| Memory leaks | 🔵 | arena_reset exists; per-object free/scope reclamation missing |
| push quadratic | 🟢 | capacity-aware arrays, doubling growth |
| Frame limit | 🟡 | 64 KiB frame per function |
| Old docs on GitHub | 🔵 | changelogs removed; dead model files next |
| Windows build crash | 🔵 | runs verified; clean build crashes, page-by-page probing fix awaiting laptop test |

Suites: make test 70 PASS, make test-native 76 PASS.

