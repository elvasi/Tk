# Tk progress — v0.9.161

Legend: 🟢 full ready · 🟡 almost done · 🟠 skeleton / little progress ·
🔴 still needs a lot of work · 🔵 bugs, errors, warnings

| Part | State | Note |
|---|---|---|
| Scanner (Tk) | 🟢 | keywords, types, line:col errors |
| Parser + AST tree (Tk) | 🟢 | retained nodes, parent links |
| ELF writer (Tk) | 🟢 | executable, no assembler/linker |
| Native codegen (Tk) | 🟡 | almost full language; floats missing, bounds checked |
| Modules | 🟡 | native loader works; no namespaces |
| Structs / enums / match | 🟡 | works; no methods, no equality |
| Arrays / strings / file I/O | 🟡 | works; capacity push, binary-safe bytes |
| Type checker (Tk) | 🟠 | stage 4; variable/parameter types missing |
| Interpreter (Tk) | 🟠 | stage 2; int/bool/string, no arrays/structs/fs yet |
| Independence | 🟡 | driver parity run/check/tokens/ast/build; C = first build + reference interpreter only |
| Bootstrap test Tk compiles Tk | 🟢 | stage1 == stage2 byte-identical, make bootstrap |
| Generics | 🟠 | fn name<T> erased stage 1; no generic structs/monomorphisation |
| opt/res | 🟠 | some/none/ok/err + unwrap; no generic payload typing |
| Windows / Mac / phone | 🟠 | PE + WinAPI print/exit/alloc done; Windows fs/argv + Mach-O missing |
| Benchmark proof | 🟠 | first numbers in docs/BENCHMARKS.md; token claim not proven on tiny programs |
| Packages, REPL, tools | 🟠 | argv/env/input done; packages/REPL next |
| Own OS (unnamed) | 🔴 | last stage, far |
| Memory leaks | 🔵 | bootstrap + generated code |
| push quadratic | 🟢 | capacity-aware arrays, doubling growth |
| Frame limit | 🟡 | 64 KiB frame per function |
| Old docs on GitHub | 🔵 | 16 changelogs + dead model files, cleanup next |
| Windows build crash | 🔵 | runs verified; clean build crashes, page-by-page probing fix awaiting laptop test |

Suites: make test 110 PASS, make test-native 120 PASS.

