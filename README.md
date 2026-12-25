# Tk — Token Programming Language

<p align="center"><img src="assets/logo.svg" alt="Tk logo" width="220"></p>

<p align="center">
  <img alt="Tk: 96.1% of code lines" src="https://img.shields.io/badge/Tk-96.1%25_of_code_lines-2f6fed">
  <img alt="License: GPL-3.0" src="https://img.shields.io/badge/license-GPL--3.0-green">
  <img alt="Status: development checkpoint" src="https://img.shields.io/badge/status-development-orange">
</p>

Tk is an AI-oriented, human-readable, statically typed programming language under development by **elvasi**.

The idea: one canonical, compact spelling for every concept, so code written by or for AI wastes fewer tokens and leaves less room for ambiguity, while staying readable for humans. On nine realistic programs Tk uses 538 tokens under tiktoken cl100k_base vs Python 654, Go 906 and Rust 864 (bench/tokens/; Go/Rust counted, not compiled on the test machine); a general claim still needs larger programs.

**Current checkpoint: v0.9.165** (22 December 2026) · Status: research preview, not production · Vision: [docs/VISION.md](docs/VISION.md) (own OS is a long-term research direction, not a commitment)

## Quick start

Honest state: **no GitHub Release is published yet**, and the
`release/` folder in git contains only release notes and checksums,
not binaries. A fresh clone builds from source (Linux, needs `cc`
for the first build only):

```sh
make            # C bootstrap 0.7.0 -> build/tk (reference, old -o syntax)
make bootstrap  # Tk-written driver builds itself -> build/tk_stage1
./build/tk_stage1 run examples/hello.tk
./build/tk_stage1 build examples/hello.tk hello   # positional output
./hello
```

Script mode needs no wrapper:

```tk
fn fib(n)
    if n<2
        ret n
    ret fib(n-1)+fib(n-2)
out(fib(10))   // 55
```

Once a Release is published, the same commands work with the
downloaded `tk-linux` / `tk-windows.exe` in place of
`./build/tk_stage1`. See [docs/RELEASING.md](docs/RELEASING.md) for
how the release pack is prepared and published, and
[docs/INDEX.md](docs/INDEX.md) for the documentation map.

## Why not Python / Go / Rust?

Python: huge ecosystem today; Tk is native, compiles hello in 0.003s and self-compiles in a few seconds, ~66x faster on our loop benchmark, and 538 vs 654 tokens on 9 realistic programs under tiktoken cl100k (see bench/tokens/).
Go: mature, simple, great tooling; Tk is smaller and AI-compact by design, far less complete.
Rust: production memory safety and performance; Tk is a 16k-line research language, easier to read whole, not a replacement today.


## Real numbers

Counted from the repository, excluding build output and the local docs archive:

- **20,866 Tk lines** in 241 `.tk` files — **96.1%** of Tk+C lines
- **839 C lines** (`src/tk.c`) — bootstrap/reference only
- Compiler: **13,298 Tk lines** in 30 files
- Tests: 111 files · Examples: 53 · Docs: 32 current files plus 14 design notes and 100 archived per-version records (see [docs/INDEX.md](docs/INDEX.md)) · Stdlib: 19 modules
- Suites: `make test` **85 PASS**, `make test-native` **79 PASS**, `tk suite` **147 PASS** (all 60 invalid test files rejected by `tk check`), `make trap-test` **26 cases** in native/interpreter/C/generated C, ARM64 emulator tests **54 PASS**, `make boot-test` boot stage 2/3 images executed in the real-mode emulator, Tk fuzz **70 PASS**, fuzz differential **60 programs** agree (native/interpreter/ARM64), Tk-interpreter differential **52 match / 0 diff**, `make win-test` Windows PE emulation (build/run/args/sys_run)
- Bootstrap: Tk driver recompiles itself **byte-identically**
- Benchmark (loop 0..100M): Tk native 0.184s, Python 12.218s, about **66x**; fib(32): Tk 0.040s, C -O2 0.009s, Python 0.504s
- 🟢 Windows laptop benchmark (2026-12-24, elvasi, PowerShell `Measure-Command`, outputs verified): fib(30) = 832040 in **65 ms**, sum 0..100M loop correct (4999999950000000) in **118 ms**, compile fib.tk in **50 ms**; sizes hello.exe **8,192 B**, fib.exe **9,216 B**, tk.exe **879,616 B** (see [docs/BENCHMARKS.md](docs/BENCHMARKS.md))

## Status — honest version

Colour legend: 🟢🟩🟡🟨🟠🟧🔴🟥🔵🟦🟣🟪🟤🟫⚫⬛⚪⬜

🟢 ready · 🟩 almost · 🟡 working · 🟨 testing · 🟠 skeleton · 🟧 stage · 🔴 lots of work · 🟥 critical · 🔵 bugs/errors/warnings · 🟦 info · 🟣 blocked · 🟪 manual step · 🟤 legacy/C · 🟫 cleanup · ⚫ unknown · ⬛ hardware unverified · ⚪ not started · ⬜ planned.

Tutorials: [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) · [docs/SCRIPTING.md](docs/SCRIPTING.md)

🟢 Ready — working and verified:

- Scanner, parser, retained AST, type checker stage 6 (rejects break/continue outside loops, immutable assignment, duplicate parameters/fields/variants, bad call arity and literal argument types, void-as-value, float remainder, array equality, incomplete/unknown struct fields, unknown enum variants, non-exhaustive match, unknown types, missing/cyclic modules), native codegen — all written in Tk
- Driver commands in Tk: `build`, `run`, `check`, `tokens`, `ast`, `keywords`, `keyword`, `repl`, `pkg [init|check|build|publish|list|search|install]`, `doctor`, `fmt`, `test`, `suite`, `interp`, `debug`, `--help`, `--version`
- Targets from the same Tk-written compiler: **Linux ELF**, **Windows PE32+ x64**, macOS Mach-O 64 (stage 1), ARM64 Linux ELF (stage 5, `.arm`), ARM64 PIE stage 3 (`.apie`, PT_INTERP linker64 + DT_NEEDED libc.so), ARM64 Mach-O stage 2 shape (`.amach`, dyld/libSystem load commands, unsigned)
- Windows clean build laptop-verified by elvasi on 2026-12-24: in `C:\Users\X\Desktop\Tk-main`, fresh `tk.exe --version` printed `Tk driver 0.9.165 (written in Tk)`, `tk.exe tokens hello.tk` and `tk.exe ast hello.tk` passed, `tk.exe build hello.tk hello.exe` printed `Tk driver: wrote hello.exe`, and `hello.exe` printed `Hello, Tk!`. Root cause of the earlier access-violation crash was fixed in commit `7516010`: `fs.read` loaded the ReadFile byte count as a qword, but ReadFile writes only a DWORD, so stale stack bits became a huge length; `fs.read`, `fs.read_bytes` and `input` now use a dword load (also emulator-verified with `tools/win_emulate.py`, `make win-test`). `tk.exe run hello.tk` then crashed the same way: the driver built an ELF temp file and called the Linux exec routine, which dereferenced the saved Linux stack pointer (null on Windows). Now `sys_host()` (0 Linux, 1 Windows, 2 macOS; `examples/sys_host.tk`) makes run/test/suite build a PE `.exe` temp on Windows, and `sys_run`/`exec_from`/`fs.make_executable` have Windows routines (CreateProcessA + WaitForSingleObject + GetExitCodeProcess, quoted command line, console handles inherited, child exit code returned; embedded quotes in arguments not escaped yet). Default `tk build hello.tk` output is `hello.exe` on a Windows host, `hello.tke` elsewhere. The run/test spawn fix landed in commit `f9cee14` and is laptop-verified by elvasi on 2026-12-24: after replacing `tk.exe` in `C:\Users\X\Desktop\Tk-main`, `tk.exe run hello.tk` printed `Hello, Tk!`, and `tk.exe test hello.tk` printed `test running hello.tk` followed by `Hello, Tk!`. It is also emulator-verified end to end (`make win-test`: build, run, run with arguments, test, sys_run, exit-code propagation)
- Language: number literals (hex `0xFF`, binary `0b1010`, underscores `1_000_000`, float exponents `1e3`/`2.5e-1`, `-9223372036854775808` INT_MIN; oversized literals, chained comparisons `3>2>1`, unknown string escapes, bare `push(...)` and assignment-as-expression rejected by the checker; `examples/literals.tk`, `tests/literals.tk`), bitwise/shift operators (`& | ^ ~ << >>`, C precedence, shift count 0..63 traps instead of wrapping, native x86-64/ARM64/interpreter/C agree; `examples/bitwise.tk`), contextual registry names (`stack`, `target`, `test`, `lock`, `step` are ordinary names until syntax claims them; only active syntax words are keywords, `tests/contextual_names.tk`), runtime `for` step expressions (variable/negative/>127, zero traps in every backend, `tests/for_step.tk`), immutable loop variables, `array_i32`-style typed array names, functions/recursion, structs, enums, match, modules via `use`, arrays with capacity doubling, strings, file I/O (text and bytes), `argc`/`argv`/`env`/`input`, option/result with unwrap traps, generics stage 1, script mode (top-level code, inferred locals, `+=`/`-=`/`*=`/`/=`/`%=`, library imports via `use`, see `examples/script_import.tk`), maps stage 1, native f64 stage 1 (one-line printing), REPL stage 1, package manifest + `pkg build` stage 1, standard library in Tk: math, json, csv, path, collections, random, time, text, canvas, framebuffer, http, tensor, bitops (examples verified native and interpreter)
- Lexical block scope in every backend (native x86-64, Tk interpreter, C reference, generated C, ARM64, assembly codegen): an inner `var`/`let` shadows the outer variable in distinct storage and the outer value and type return at `}`; a declaration is visible only after its initializer, so inner `var x=x+1` reads the outer `x`; `for` and match bindings live only in their body/arm and are immutable; use or assignment before declaration or after the block is a type error in Tk and C alike. Compound assignment (`+=`/`-=`/`*=`/`/=`/`%=`) inside explicit `fn` works in Tk and C for plain, index, field, index-field and field-index targets (`tests/block_scope.tk`, `tests/compound_assign.tk`, `examples/block_scope.tk`). Script mode keeps bare-assignment declaration, scoped to the block, and typed functions require `var`/`let`
- Array element types are checked: mixed literals (`[1,"x"]`, `[1,2.5]`), mixed `push` and mixed index assignment are type errors in the Tk checker (native code used to print a string element as a raw pointer or segfault), inferred array equality (`var a=[1]` then `a==b`) is rejected like declared array equality, and pushing a row (`rows=push(rows,[10,20])`) keeps the nested-array type so `rows[0][1]` reads correctly natively. Struct field commas are optional in every backend (`stc Point { x:i32 y:i32 }`; the Tk interpreter used to read every field as field 0). Unknown element/value types are not judged, so generic code does not false-positive (`tests/array_homogeneity.tk`, `tests/struct_no_comma.tk`, `examples/array_types.tk`, `examples/nested_arrays.tk`, `tests/invalid_mixed_array_*.tk`, `tests/invalid_array_eq_inferred.tk`)
- Runtime traps: array bounds, division by zero (integer and float), integer overflow (including negating INT_MIN), shift count out of range, string index, unwrap on none/err, `argv` index out of bounds and `str.slice` out of bounds (both used to segfault or return garbage; now exit 1 in native/interpreter/C/generated C, `make trap-test`). Top-level `const` values work in every backend and a local/parameter with the same name shadows the const; `elif` works in explicit `fn main` programs as well as script mode; the checker rejects missing return on some path, bare `ret` in a value function, a value returned from an explicit `v0d` function, `fn main` with parameters or a non-integer return, string index assignment (including a string struct field), struct/enum equality (including direct enum literals), `for-in` over a string or a non-array call, non-integer range bounds/step, duplicate/local `const`, and type errors inside imported modules, not only the entry file (`tests/break_fix2_regressions.tk`, `tests/break_fix3_regressions.tk`, `tests/invalid_*.tk`). Native `for x in items()` over a call/field/push iterable evaluates once into a hidden slot and matches the interpreter. Interpreter `push` appends in place at the arena top: 100,000 pushes went from timeout (>10s) to 0.83s on this VM. New stdlib modules: `base64.tk` (RFC 4648 encode/decode, `examples/base64.tk`) and `hex.tk` (lowercase hex encode, upper/lower decode, invalid input returns an empty array, `examples/hex.tk`). Narrow integer types (`i8`/`i16`/`i32`/`u8`/`u16`/`u32`) are range-checked on declaration, assignment, parameter passing, return and struct-field stores in native x86-64, ARM64, the Tk interpreter, the C reference interpreter and generated C: `var x:i32=2147483647; x=x+1` traps with `integer overflow` instead of printing 2147483648 (`tests/narrow_ints.tk`, `make trap-test`). Honest limits: array elements, enum payloads and match bindings are untyped 64-bit slots and are not narrow-checked yet; general `i64` arithmetic overflow traps on x86-64/C but not on ARM64 yet
- Logic precedence is standard in every backend: `&&` binds tighter than `||` with short-circuiting, so `true||false&&false` is 1 and `false&&true||true` is 1 in native x86-64, the Tk interpreter, ARM64, assembly codegen and the C reference (native used to be right-recursive and the interpreter left-to-right at one level, so each got one of those wrong; `tests/logic_precedence.tk`). Interpreter recursion past call depth 60 is a clean `call depth limit exceeded` error, not a driver segfault (the old limit of 80 sat above the ~76 depth where 8 KiB native frames ran out). A comparison or logical expression is `bol` in the Tk checker, whatever its operands: `var b:bol=1<2` and `var c:bol="a"=="a"` are accepted and `var x:i32=1<2` is rejected, matching the C reference (the checker used to judge only the first literal token, so the first two were rejected as int/str; `tests/bol_comparison.tk`, `tests/invalid_int_comparison.tk`). `out(...)` prints the same in every backend: `bol` as `true`/`false`, arguments space-separated on one line, and `out()` as a blank line, matching the C reference (native, interpreter, ARM64 and assembly codegen used to print `1`/`0` with a newline per argument; `tests/out_bool_multi.tk`)
- Canonical compact spellings in examples and stdlib: `ret`, `els`, `whl`, `brk`, `cnt`, `stc`, `enm`, `mtc`. Long forms (`return`, `else`, `while`, `struct`, `enum`, `match`) remain supported legacy aliases because the compiler and tests still use them; new code should write `ret`
- Tk builds Tk with no C: `tools/build_no_c.sh` uses a shipped Tk binary from `release/` to compile the driver, byte-identical. That binary is not in git yet (see Quick start); without it the script says so and points at `make bootstrap`
- Arena allocator stage 1 on Linux (256 MB bump arena, `arena_reset()` rewinds it; invalidates live allocations)

🟩 Almost:

- Standard library stage 1 modules (json/csv/path/collections/random/time/math/text) tested native + interpreter; collections sort is bottom-up merge sort O(n log n); nested JSON, clock builtin and crypto random are later stages
- TkForge 0.6.0: highlighting, autocomplete, hover, outline, go-to-definition, diagnostics, Run/Build/Check/Debug/Format; real Linux screenshot verified, Windows GUI untested

🟡 Working:

- Native codegen: f64 stage 1 (3-decimal printing), no namespaces

🟨 Testing:

- Windows Winsock stage 1: `net.*` compiles to PE with `ws2_32.dll` imports verified, but it has not been run on the Windows laptop yet. The Windows clean build and the `tk.exe run`/`tk.exe test` spawn fix (commit `f9cee14`) are laptop-verified (see Ready above); Winsock remains the unrun Windows piece

🟠 Skeleton:

- Type checker types literal/variable expressions; full inference still missing
- Generics: type parameters erased, no generic structs

🟧 Stage:

- Tk interpreter stage 3: structs, enums, match, modules, opt/res, generics, fs/str builtins; `tk interp file.tk`; float values, float arrays and map array-fields match native
- Packages: manifest validation, `pkg build`, local registry stage 1 (`pkg publish/list/search/install`, flat `tk-registry.txt`); no network registry or dependency resolution

🟣 Blocked:

- CI workflow push rejected by GitHub permissions; workflow file ready locally
- GitHub Languages bar cannot show Tk until Linguist adds it after wider public usage; grammar and samples are ready

🟪 Manual:

- GitHub Release unpublished (binaries prepared; publishing is a manual step)

🔵 Bugs / quirks:

- Generated C does not support struct-element field assignment (`ps[0].y=9`, plain or compound) yet; the C reference interpreter, native and Tk interpreter do
- ARM64 struct/enum variable names must be unique program-wide (lowering limit); shadowing a struct/enum variable with a plain variable of the same name is rejected on ARM64 instead of miscompiling

🟥 Critical:

- None known open at this checkpoint. The last critical bug, the Windows clean-build access violation, was root-caused and fixed (commit `7516010`) and the fix is laptop-verified; the Windows `run`/`test` spawn crash that followed was fixed in commit `f9cee14` and is also laptop-verified

🟦 Info:

- The numbers above are counted from this repository, not estimated: 20,866 Tk lines in 241 `.tk` files, compiler 13,298 lines in 30 files, C 839 lines, 96.1% of Tk+C lines, 111 test files (60 invalid), 53 examples, 19 stdlib modules
- Token proof so far is nine small realistic programs (Tk 538 vs Python 654 tokens, tiktoken cl100k_base); larger programs and other tokenizers are still needed before a general claim

⬛ Hardware unverified:

- macOS Mach-O has never been run on a Mac
- ARM64, Android and iOS/Mac ARM outputs are emulator/file-shape verified only; none has been run on real ARM, Android or Apple hardware yet

🔴 Lots of work:

- ARM64 stage 5: `tk build hello.tk hello.arm` writes an ARM64 ELF (integer functions with calls/recursion, variables/expressions, `if`/`els`, `whl`, `for` ranges and for-in, static integer arrays and known strings in main with bounds traps, integer structs and enums/match, `out` integer/string, return value; other constructs rejected); `hello.apie` writes a bionic-shaped position-independent ET_DYN variant for the Android route (PT_INTERP `/system/bin/linker64`, DT_NEEDED `libc.so`, still raw syscalls, no PLT/APK/device run); `hello.amach` writes an ARM64 Mach-O with dyld/libSystem load commands (unsigned, stage 2 shape). Consoles stage 2: `examples/console_game.tk` pad-bitmask + framebuffer game logic verified native/interpreter/generated-C identical, PC only, no console target. Verified by file type, disassembly and a small instruction emulator differential against native (`tools/arm64_tests.sh`, plus 60-program `tools/fuzz_differential.py`); not run on ARM or Apple hardware yet. Android route: [docs/ANDROID.md](docs/ANDROID.md); consoles: [docs/CONSOLES.md](docs/CONSOLES.md)
- Token claim proven on 9 small programs (538 vs Python 654, Go 906, Rust 864, tiktoken cl100k); larger programs still needed
- Own OS: boot stage 3 loader+keyboard-echo kernel written by Tk, executed in `tools/boot_emulate.py` (`make boot-test`, scripted keys) plus disassembly; not qemu/hardware booted, unnamed by elvasi's choice, last in the vision
- Memory is not freed per object during a run; arena reset exists, scope-exit reclamation is future work

🟤 Legacy/C:

- C bootstrap still used as reference interpreter/test runner; deleting it waits for published release binaries

🟫 Cleanup:

- Old design notes and the archived per-version records still need pruning (see [docs/INDEX.md](docs/INDEX.md)); stale descriptions are updated when a feature changes, and files are never touched only to refresh timestamps

⚫ Unknown:

- Real-world use is unproven: no outside users are confirmed yet, and behaviour on larger programs, other tokenizers and real Mac/ARM/Android hardware is unknown until it is run there

⚪ Not started:

- Window GUI, TLS, GPU tensors

⬜ Planned:

- Consoles (Xbox/PlayStation/Nintendo, dev-kit gated), Android/iOS app packaging, own OS kernel last

Vision: run on iPhone, Android, Windows, Mac, Linux and the top 10 OSes; easy for AI to read, write, learn and understand; compact, efficient, low memory/power; final stage Tk runs its own OS. See [docs/VISION.md](docs/VISION.md).

Docs index: [docs/INDEX.md](docs/INDEX.md) · History: [docs/HISTORY.md](docs/HISTORY.md) · Progress colours: [docs/PROGRESS.md](docs/PROGRESS.md) · Benchmarks: [docs/BENCHMARKS.md](docs/BENCHMARKS.md)

## Example

```tk
fn main()->i32 {
  out("Hello, I am elvasi")
  out(2+3)
  for i in 1..6 {
    out(i)
  }
  ret 0
}
```

## Build and test

Linux. Two programs, do not mix them: `make` builds the C
bootstrap 0.7.0 (`build/tk`, reference interpreter/test runner, old
build syntax `./build/tk build hello.tk -o hello.tke` via generated
C). The Tk-written driver 0.9.165 (`build/tk_stage1` after
`make bootstrap`, or a release `tk`) uses positional output with no
`-o` flag: `tk build hello.tk [output]`. `make help` lists targets.

```sh
make
make test
make test-native
make bootstrap
make suite
make trap-test
```

Build Tk with Tk only, no C compiler (needs a shipped binary in
`release/`, which is not in git until a Release is published):

```sh
sh tools/build_no_c.sh
```

Windows: use the ready `tk.exe` from a release when available, or build the C bootstrap with MSYS2 UCRT64 (`pacman -S --needed mingw-w64-ucrt-x86_64-gcc make`). See [docs/WINDOWS-UCRT64.md](docs/WINDOWS-UCRT64.md).

## Commands

```sh
tk --version
tk keywords
tk tokens <file.tk>
tk ast <file.tk>
tk check <file.tk>
tk run <file.tk>
tk build <file.tk> [output]   # .exe = Windows PE, .mac = Mach-O, .arm = ARM64 ELF stage 5, .apie = ARM64 PIE, .amach = ARM64 Mach-O stage 2 shape, else Linux ELF
tk repl
tk pkg
```

## Examples

53 examples in `examples/`, including script mode with library imports (`examples/script_import.tk`, `examples/text.tk`), native f64, JSON,
collections, seeded random, time/date and math library examples, the
ARM64 stage 5 subset (`examples/arm64.tk`, `examples/arm64_structs.tk`),
terminal games (`examples/game_guess.tk`, `examples/canvas_game.tk`),
a website generator that writes HTML (`examples/website.tk`), a tiny
AI perceptron that learns the AND rule (`examples/ai_perceptron.tk`),
a terminal canvas (`examples/canvas.tk`), an HTTP request handler
(`examples/http_server.tk`), a real Linux socket HTTP server
(`examples/http_socket_server.tk`; `make socket-test` curls it) and
integer plus f64 tensor matrix multiplication (`examples/tensor.tk`,
`examples/tensor_f64.tk`), backed by 19 library modules in `stdlib/` (math, json, csv, path,
collections, random, time, text, canvas, framebuffer, http, tensor,
bitops, bytecell, u128, utf8_stream, heap, base64, hex). Honest limits: no
window/colour graphics, sockets are Linux-verified with Windows Winsock
stage 1 still unrun and no TLS yet, and no GPU tensors yet; those are
future stages.

## License

Copyright (C) 2026 elvasi

Tk is free software licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for the full text. Modified versions that are distributed must remain under GPL-3.0 with source code available and copyright notices preserved.

The Tk name and logo are not covered by the GPL; see [TRADEMARK.md](TRADEMARK.md).
