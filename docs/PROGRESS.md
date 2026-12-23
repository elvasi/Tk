# Tk progress — v0.9.165

Legend: 🟢🟩🟡🟨🟠🟧🔴🟥🔵🟦🟣🟪🟤🟫⚫⬛⚪⬜

🟢 full ready · 🟩 almost · 🟡 working · 🟨 testing · 🟠 skeleton ·
🟧 stage · 🔴 lots of work · 🟥 critical · 🔵 bugs, errors, warnings ·
🟦 info · 🟣 blocked · 🟪 manual step · 🟤 legacy/C · 🟫 cleanup ·
⚫ unknown · ⬛ hardware unverified · ⚪ not started · ⬜ planned

| Part | State | Note |
|---|---|---|
| Scanner (Tk) | 🟢 | keywords, types, line:col errors |
| Parser + AST tree (Tk) | 🟢 | retained nodes, parent links |
| ELF writer (Tk) | 🟢 | executable, no assembler/linker |
| Native codegen (Tk) | 🟡 | almost full language; bitwise/shift operators native, f64 stage 1 one-line printing, bounds checked, narrow integer range traps, float division-by-zero trap |
| Modules | 🟡 | native loader works; no namespaces |
| Structs / enums / match | 🟡 | works; no methods, no equality |
| Arrays / strings / file I/O | 🟡 | works; capacity push, binary-safe bytes |
| Type checker (Tk) | 🟡 | stage 6; literal/variable expression typing plus loop-control, immutability, call arity/type, struct/enum/match, unknown-type and module checks; missing-return-on-some-path, bare ret, main signature, string-index assignment, struct/enum equality, for-in string/non-array call, range bound/step types, void return value, enum literal equality, string field index assignment, duplicate/local const and imported module bodies rejected/checked; all 49 invalid test files rejected; no full inference |
| Interpreter (Tk) | 🟡 | stage 3; structs/enums/match/modules/opt-res/generics/fs-str builtins; float arrays and map array-fields match native; 28/28 non-socket examples match native |
| Independence | 🟡 | 18,740 Tk lines in 219 files (96.0% of Tk+C); tk suite/fuzz/count in Tk; C = first build + reference only; Python emulator/BPE, shell bootstrap, JS editor remain |
| Bootstrap test Tk compiles Tk | 🟢 | stage1 == stage2 byte-identical, make bootstrap |
| Generics | 🟠 | fn name<T> erased stage 1; no generic structs/monomorphisation |
| opt/res | 🟠 | some/none/ok/err + unwrap; no generic payload typing |
| Windows / Mac / phone | 🟠 | PE clean build laptop-verified by elvasi 2026-12-24 (fresh tk.exe version/tokens/ast, `tk.exe build hello.tk hello.exe` wrote hello.exe, hello.exe printed `Hello, Tk!`; root-cause fix commit 7516010); Windows Winsock stage 1 still unrun on Windows; Mach-O stage 1 unverified; ARM64 ELF stage 5 with functions/recursion/arrays/strings/structs/enums, emulator-differential verified, not run on ARM yet; Android PIE (.apie) stage 3 bionic shape (PT_INTERP linker64 + DT_NEEDED libc.so, raw syscalls, no PLT/APK/device), app packaging pending; ARM64 Mach-O (.amach) stage 2 shape dyld/libSystem load commands, unsigned; consoles stage 2 engine-route prototype on PC (examples/console_game.tk native/interp/generated-C identical), no console target (docs/CONSOLES.md) |
| Benchmark proof | 🟠 | first numbers in docs/BENCHMARKS.md; 538 tokens vs Python 654, Go 906, Rust 864 on 9 realistic programs, tiktoken cl100k, bench/tokens/ (Go/Rust counted only) |
| Games / web / AI | 🟠 | terminal guess + canvas bounce game, HTML generator, perceptron; libraries: terminal canvas, HTTP parse/route/response served over Linux net.* sockets (curl-tested) and Windows Winsock stage 1 (ws2_32 PE imports objdump-verified, not run on Windows yet); RGB framebuffer + PPM export, integer + f64 tensor matmul/transpose; native+interp verified, in tk suite; no window backend, TLS, or GPU tensors yet |
| Script mode | 🟢 | top-level code, inferred locals, compound assignment, library imports via use; examples/script.tk, examples/script_import.tk, examples/text.tk |
| Packages, REPL, tools | 🟡 | pkg check/build + local registry stage 1 (publish/list/search/install), REPL variables/clear, debugger trace stage 1 (`tk debug file.tk [break-word]`); no network registry or stepping yet |
| ARM64 target | 🟠 | stage 5: .arm ELF + .apie PIE stage 3 bionic shape + .amach Mach-O stage 2 shape, integer functions/calls/recursion, vars/expressions, if/whl/for/for-in, static arrays + known strings in main with bounds traps, integer structs + enums/match lowered to plain variables, out int/string, unsupported rejected; emulator + 60-program fuzz differential PASS, no ARM/Apple hardware yet |
| Consoles | 🔴 | Xbox/PlayStation/Nintendo stage 2 engine-route prototype on PC only (examples/console_game.tk); dev kits, SDKs, signing and certification are external gates (docs/CONSOLES.md) |
| Own OS (unnamed) | 🟠 | boot stage 3 loader+keyboard-echo kernel, executed in tools/boot_emulate.py (make boot-test) + disassembly; not qemu/hardware booted |
| TkForge editor | 🟡 | highlighting/snippets/autocomplete/hover/run/build + tk check diagnostics; headless tests PASS, no real VS Code GUI test yet |
| Memory leaks | 🔵 | arena_reset exists; per-object free/scope reclamation missing |
| push quadratic | 🟢 | capacity-aware arrays, doubling growth |
| Frame limit | 🟡 | 8 KiB frame per function on Linux/Mac (16 KiB Windows), 1000 variable slots guarded; break-it pass: recursion depth 1000 native, 300 nested parens check, exact string-index traps, interpreter call-depth limit 80, nesting limit 250 clean error |
| Compiler duplication | 🟫 | shared compiler/byte_writer.tk for ELF/PE/Mach-O, one scan_token_text/scan_num_text/blob-lookup set in file_scanner.tk, dead helpers removed; compiler 10,206 -> 10,119 lines then, hello targets byte-identical |
| Old docs on GitHub | 🔵 | docs/INDEX.md separates current/design/archive; legacy per-version copies still at docs/ top level on GitHub (no deletions yet), archive copies now uploaded |
| Windows clean build | 🟢 | laptop-verified by elvasi 2026-12-24: fresh tk.exe in C:\Users\X\Desktop\Tk-main printed version, tokens/ast passed, `tk.exe build hello.tk hello.exe` printed `Tk driver: wrote hello.exe`, and hello.exe printed `Hello, Tk!`. Earlier crash root cause (commit 7516010, found via tools/win_emulate.py / make win-test): ReadFile DWORD byte count was loaded as a qword in fs.read/fs.read_bytes/input, stale stack bits became a huge length; dword-load fix also emulator-verified. Windows Winsock stage 1 remains 🟨 unrun on Windows |
| Windows run/test spawn | 🟨 | `tk.exe run hello.tk` crashed after the clean-build fix: ELF temp + Linux exec routine dereferenced the saved Linux stack pointer (null on Windows). Fixed with sys_host() (0 Linux/1 Windows/2 macOS) host-aware PE temp for run/test/suite, CreateProcessA/WaitForSingleObject/GetExitCodeProcess routines for sys_run/exec_from, fs.make_executable no-op success on Windows, macOS exec/sys_run return 127 instead of Linux syscalls, default build output .exe on Windows host. Emulator-verified (make win-test: build/run/args/test/sys_run/exit code); laptop retest pending; embedded quotes in spawn arguments not escaped yet |

| Contextual names | 🟢 | registry words without syntax (stack/target/test/lock/step) are ordinary names in Tk driver + C; active syntax words stay keywords; tests/contextual_names.tk |
| For step | 🟢 | runtime step expression evaluated once in native/ARM64/codegen/interpreter/C; variable/negative/>127 agree, zero traps exit 1 everywhere; loop variables immutable in checker |
| Literals + break-fix | 🟢 | hex/binary/underscore integers, float exponents, INT_MIN literal in native/ARM64/codegen/interpreter/C/generated C; shift count and INT_MIN negation trap exit 1 everywhere; chained comparisons, oversized literals, unknown escapes, bare push and assignment-as-expression rejected; brk after an inner loop fixed (loop labels now popped); tests/literals.tk, examples/literals.tk |
| Break-fix round 2 | 🟢 | argv/slice bounds trap exit 1 in native/interpreter/C/generated C (argv used to segfault/leak env pointers, slice returned garbage); const works in interpreter and locals shadow consts natively; len(string element), struct array fields, nested field chains, ps[i].field read/write, unary on field/index (!struct.field segfaulted) and int-to-float declaration/assignment/return fixed; empty strings print blank in interpreter; elif in explicit fn main; base64 stdlib; interpreter push in-place append (100k pushes timeout -> 0.83s); slice bounds check no longer strlen-scans the whole source (bootstrap back to ~54s on this VM); tests/break_fix2_regressions.tk |
| Break-fix round 3 | 🟢 | checker parity with C reference: explicit v0d returning a value, direct enum literal equality, string field index assignment, for-in over a non-array call, and non-integer range bound/step rejected; imported module bodies type-checked once (diamond imports deduplicated, no main required in libraries) instead of building garbage from a bad library return; native for-in over call/field/push iterable evaluates once into a hidden slot and matches interpreter; checker blob lookup no longer copies the remaining blob per search (check driver 3.1s -> 1.9s on this VM, module checking included); hex stdlib; tests/break_fix3_regressions.tk |
Suites: make test 76 PASS, make test-native 78 PASS, tk suite 125 PASS, make trap-test PASS 26 cases (native/interp/C/generated C), ARM64 emulator 48 PASS, Tk fuzz 70 PASS, fuzz differential 60 programs PASS, Tk-interpreter differential 49 match / 0 diff, socket test PASS, boot test PASS (stage 2/3 images executed in tools/boot_emulate.py), make win-test PASS (Windows PE emulation: build/run/args/test/sys_run). Bootstrap stage1 == stage2 byte-identical.

