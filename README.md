# Tk — Token Programming Language

<p align="center"><img src="assets/logo.svg" alt="Tk logo" width="220"></p>

<p align="center">
  <img alt="Tk: 96.1% of code lines" src="https://img.shields.io/badge/Tk-96.1%25_of_code_lines-2f6fed">
  <img alt="License: GPL-3.0" src="https://img.shields.io/badge/license-GPL--3.0-green">
  <img alt="Status: development checkpoint" src="https://img.shields.io/badge/status-development-orange">
</p>

Tk is an AI-oriented, human-readable, statically typed programming language under development by **elvasi**.

The idea: one canonical, compact spelling for every concept, so code written by or for AI wastes fewer tokens and leaves less room for ambiguity, while staying readable for humans. On nine realistic programs Tk uses 538 tokens under tiktoken cl100k_base vs Python 654, Go 906 and Rust 864 (bench/tokens/; Go/Rust counted, not compiled on the test machine); a general claim still needs larger programs.

**Current checkpoint: v0.9.164** (22 December 2026) · Status: research preview, not production · Vision: [docs/VISION.md](docs/VISION.md) (own OS is a long-term research direction, not a commitment)

## Quick start

```sh
# download tk-linux / tk-windows.exe from Releases when published
chmod +x tk-linux
./tk-linux run examples/hello.tk
./tk-linux build examples/hello.tk   # writes hello.tke
./hello.tke
```

## Why not Python / Go / Rust?

Python: huge ecosystem today; Tk is native, compiles hello in 0.003s and self-compiles in about 0.9s, ~66x faster on our loop benchmark, and 538 vs 654 tokens on 9 realistic programs under tiktoken cl100k (see bench/tokens/).
Go: mature, simple, great tooling; Tk is smaller and AI-compact by design, far less complete.
Rust: production memory safety and performance; Tk is a 15k-line research language, easier to read whole, not a replacement today.


## Real numbers

Counted from the repository, excluding build output and the local docs archive:

- **15,940 Tk lines** in 168 `.tk` files — **96.1%** of Tk+C lines
- **646 C lines** (`src/tk.c`) — bootstrap/reference only
- Compiler: **9,545 Tk lines** in 29 files
- Tests: 56 files · Examples: 41 · Docs: 30 files · Stdlib: 15 modules
- Suites: `make test` **70 PASS**, `make test-native` **76 PASS**, `tk suite` **77 PASS** (all 24 invalid test files rejected by `tk check`)
- Bootstrap: Tk driver recompiles itself **byte-identically**
- Benchmark (loop 0..100M): Tk native 0.184s, Python 12.218s, about **66x**; fib(32): Tk 0.040s, C -O2 0.009s, Python 0.504s

## Status — honest version

Colour legend: 🟢 ready · 🟩 almost · 🟡 working · 🟨 testing · 🟠 skeleton · 🟧 stage · 🔴 lots · 🟥 critical · 🔵 bugs · 🟦 info · 🟣 blocked · 🟪 manual · 🟤 legacy/C · 🟫 cleanup · ⚫ unknown · ⬛ hardware · ⚪ not started · ⬜ planned.

Tutorials: [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md) · [docs/SCRIPTING.md](docs/SCRIPTING.md)

🟢 Ready — working and verified:

- Scanner, parser, retained AST, type checker stage 6 (rejects break/continue outside loops, immutable assignment, duplicate parameters/fields/variants, bad call arity and literal argument types, void-as-value, float remainder, array equality, incomplete/unknown struct fields, unknown enum variants, non-exhaustive match, unknown types, missing/cyclic modules), native codegen — all written in Tk
- Driver commands in Tk: `build`, `run`, `check`, `tokens`, `ast`, `keywords`, `keyword`, `repl`, `pkg [init|check|build|publish|list|search|install]`, `doctor`, `fmt`, `test`, `suite`, `interp`, `debug`, `--help`, `--version`
- Targets from the same Tk-written compiler: **Linux ELF**, **Windows PE32+ x64**, macOS Mach-O 64 (stage 1), ARM64 Linux ELF (stage 5, `.arm`), ARM64 PIE (`.apie`), ARM64 Mach-O (stage 1, `.amach`)
- Windows verified on a real laptop: `hello.exe` prints and exits 0; `--version`, `keywords`, `tokens`, `ast` work; a debug driver compiled a user program on Windows and it ran
- Language: functions/recursion, structs, enums, match, modules via `use`, arrays with capacity doubling, strings, file I/O (text and bytes), `argc`/`argv`/`env`/`input`, option/result with unwrap traps, generics stage 1, script mode (top-level code, inferred locals, `+=`/`-=`/`*=`/`/=`/`%=`, library imports via `use`, see `examples/script_import.tk`), maps stage 1, native f64 stage 1 (one-line printing), REPL stage 1, package manifest + `pkg build` stage 1, standard library in Tk: math, json, csv, collections, random, time, text, canvas, framebuffer, http, tensor, bitops (examples verified native and interpreter)
- Runtime traps: array bounds, division by zero, integer overflow, string index, unwrap on none/err
- Tk builds Tk with no C: `tools/build_no_c.sh` uses a shipped Tk binary to compile the driver, byte-identical
- Arena allocator stage 1 on Linux (256 MB bump arena, `arena_reset()` rewinds it; invalidates live allocations)

🟩 Almost:

- Standard library stage 1 modules (json/csv/collections/random/time/math/text) tested native + interpreter; collections sort is bottom-up merge sort O(n log n); nested JSON, clock builtin and crypto random are later stages
- TkForge 0.6.0: highlighting, autocomplete, hover, outline, go-to-definition, diagnostics, Run/Build/Check/Debug/Format; real Linux screenshot verified, Windows GUI untested

🟡 Working:

- Native codegen: f64 stage 1 (3-decimal printing), no namespaces

🟨 Testing:

- Windows clean `tk.exe build test.tk test.exe` crashed; a fix (16 KiB frame, page-by-page stack probing) is ready and awaiting laptop verification

🟠 Skeleton / 🟧 stage:

- Type checker types literal/variable expressions; full inference still missing
- Tk interpreter stage 3: structs, enums, match, modules, opt/res, generics, fs/str builtins; `tk interp file.tk`; float values, float arrays and map array-fields match native
- Generics: type parameters erased, no generic structs
- Packages: manifest validation, `pkg build`, local registry stage 1 (`pkg publish/list/search/install`, flat `tk-registry.txt`); no network registry or dependency resolution

🟣 Blocked:

- CI workflow push rejected by GitHub permissions; workflow file ready locally
- GitHub Languages bar cannot show Tk until Linguist adds it after wider public usage; grammar and samples are ready

🟪 Manual:

- GitHub Release unpublished (binaries prepared; publishing is a manual step)

🔵 Bugs / quirks:

- Reserved variable names include `stack`, `queue`, `target`, `total`, `error`, `data`

🔴 Lots of work / ⬛ hardware unverified:

- macOS Mach-O has never been run on a Mac
- ARM64 stage 5: `tk build hello.tk hello.arm` writes an ARM64 ELF (integer functions with calls/recursion, variables/expressions, `if`/`els`, `whl`, `for` ranges and for-in, static integer arrays and known strings in main with bounds traps, integer structs and enums/match, `out` integer/string, return value; other constructs rejected); `hello.apie` writes a position-independent ET_DYN variant for the Android route; `hello.amach` writes an ARM64 Mach-O (macOS shape, unsigned, stage 1). Verified by file type, disassembly and a small instruction emulator differential against native (`tools/arm64_tests.sh`, plus 60-program `tools/fuzz_differential.py`); not run on ARM or Apple hardware yet. Android route: [docs/ANDROID.md](docs/ANDROID.md); consoles: [docs/CONSOLES.md](docs/CONSOLES.md)
- Token claim proven on 9 small programs (538 vs Python 654, Go 906, Rust 864, tiktoken cl100k); larger programs still needed
- Own OS: boot sector stage 2 loader+kernel stub written by Tk, disassembly verified, not emulator-booted, unnamed by elvasi's choice, last in the vision
- Memory is not freed per object during a run; arena reset exists, scope-exit reclamation is future work
- 🟤 Legacy/C: C bootstrap still used as reference interpreter/test runner; deleting it waits for published release binaries
- ⚪ Not started: window GUI, TLS, GPU tensors
- ⬜ Planned: consoles (Xbox/PlayStation/Nintendo, dev-kit gated), Android/iOS app packaging, own OS kernel last

Vision: run on iPhone, Android, Windows, Mac, Linux and the top 10 OSes; easy for AI to read, write, learn and understand; compact, efficient, low memory/power; final stage Tk runs its own OS. See [docs/VISION.md](docs/VISION.md).

History: [docs/HISTORY.md](docs/HISTORY.md) · Progress colours: [docs/PROGRESS.md](docs/PROGRESS.md) · Benchmarks: [docs/BENCHMARKS.md](docs/BENCHMARKS.md)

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

Linux:

```sh
make
make test
make test-native
```

Build Tk with Tk only, no C compiler:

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
tk build <file.tk> [output]   # .exe = Windows PE, .mac = Mach-O, .arm = ARM64 ELF stage 5, .apie = ARM64 PIE, .amach = ARM64 Mach-O stage 1, else Linux ELF
tk repl
tk pkg
```

## Examples

40 examples in `examples/`, including script mode with library imports (`examples/script_import.tk`, `examples/text.tk`), native f64, JSON,
collections, seeded random, time/date and math library examples, the
ARM64 stage 5 subset (`examples/arm64.tk`, `examples/arm64_structs.tk`),
terminal games (`examples/game_guess.tk`, `examples/canvas_game.tk`),
a website generator that writes HTML (`examples/website.tk`), a tiny
AI perceptron that learns the AND rule (`examples/ai_perceptron.tk`),
a terminal canvas (`examples/canvas.tk`), an HTTP request handler
(`examples/http_server.tk`), a real Linux socket HTTP server
(`examples/http_socket_server.tk`; `make socket-test` curls it) and
integer plus f64 tensor matrix multiplication (`examples/tensor.tk`,
`examples/tensor_f64.tk`), backed by 14 library modules in `stdlib/` (math, json,
collections, random, time, text, canvas, framebuffer, http, tensor,
bitops, bytecell, u128, utf8_stream). Honest limits: no
window/colour graphics, sockets are Linux-native only with no TLS
yet, and no GPU tensors yet; those are future stages.

## License

Copyright (C) 2026 elvasi

Tk is free software licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for the full text. Modified versions that are distributed must remain under GPL-3.0 with source code available and copyright notices preserved.

The Tk name and logo are not covered by the GPL; see [TRADEMARK.md](TRADEMARK.md).
