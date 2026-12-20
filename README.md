# Tk — Token Programming Language

<p align="center"><img src="assets/logo.svg" alt="Tk logo" width="220"></p>

Tk is an AI-oriented, human-readable, statically typed programming language under development by **elvasi**.

The idea: one canonical, compact spelling for every concept, with stable numeric IDs for keywords, operators and punctuation. Code written by or for AI should waste fewer tokens and leave less room for ambiguity, while staying readable for humans.

**Current checkpoint: v0.9.104**

## Status — honest version

- The active compiler is a **C11 bootstrap (v0.7.0)**. `tk build` generates temporary C and invokes the host `cc`; Tk is **not yet self-hosted**.
- A growing set of compiler components and libraries is written **in Tk itself** and covered by regression tests: a streaming-lexer contract, front-end token/operator tables, a canonical vocabulary registry, pure-Tk bit operations, exact i64/u128 helpers, a seven-byte inline byte cell, an incremental UTF-8 validator, a first self-hosting lexer stage, and the start of a Tk-owned x86-64 instruction encoder.
- The compact canonical spellings (`els`, `whl`, `ret`, `brk`, …) are specified in `vocab/core.tkv` and `spec/TK-1.0.ebnf`, but the bootstrap parser still uses the legacy long spellings.
- Not yet implemented: Tk-native file I/O, dynamic arrays/storage, integrated parser/AST lowering, structs/enums/match in the active compiler, and direct PE/ELF emission.

v0.9.104 fixes two interpreter semantic defects: `&&` and `||` now short-circuit, and integer relational comparisons use exact signed 64-bit comparison instead of conversion to `double`.

The full checkpoint-by-checkpoint history lives in [docs/HISTORY.md](docs/HISTORY.md). The 1.0 release gate is tracked in [docs/V1.0-RELEASE-GATE.md](docs/V1.0-RELEASE-GATE.md) and currently reports NOT READY.

## Example

```tk
#tk 0.1
#mode app

fn main()->i32 {
  let message:str="Hello, Tk!"
  var count:i32=3
  count=count/1
  out(message)
  return 0
}
```

## Build and test

Linux:

```sh
make
make test
make test-native
```

Windows (MSYS2 UCRT64): install GCC and Make with `pacman -S --needed mingw-w64-ucrt-x86_64-gcc make`, then run the same `make` commands from the UCRT64 terminal. See [docs/WINDOWS-UCRT64.md](docs/WINDOWS-UCRT64.md).

## Commands

```sh
./build/tk --version
./build/tk keywords
./build/tk tokens <file.tk>
./build/tk ast <file.tk>
./build/tk check <file.tk>
./build/tk run <file.tk>
./build/tk build <file.tk>            # native .tke executable
./build/tk build <file.tk> -o output.tke
```

A `.tke` file is a native executable for the host target (PE on Windows, ELF on Linux) and runs without the Tk compiler. The C backend behind it is temporary bootstrap infrastructure; direct Tk-owned code generation and self-hosting are future milestones.

## Current native subset

- Typed functions and a zero-argument `main()`
- `let` / `var`, primitive integer, float, boolean and string values
- Arithmetic, comparisons, logical and unary operators
- Function calls, `if` / `else`, blocks and `return`
- `out(...)` and `print(...)` console output
- String equality and inequality

See [docs/NATIVE_BACKEND.md](docs/NATIVE_BACKEND.md) for exact limitations. Unsupported constructs should fail with `TK-B004`, never silently compile incorrectly.

## What Tk is made of

GitHub's language bar does not recognise `.tk` files yet, so it only shows the C bootstrap. Counting the repository directly (code only, docs excluded):

- **Tk: 72.3%** by size, 77.8% by lines (97 files)
- C bootstrap: 10.9%
- Makefile and scripts: the rest

The goal is for the C share to shrink to zero as Tk becomes self-hosting.

## License

Copyright (C) 2026 elvasi

Tk is free software licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for the full text. Modified versions that are distributed must remain under GPL-3.0 with source code available and copyright notices preserved.

The Tk name and logo are not covered by the GPL; see [TRADEMARK.md](TRADEMARK.md).
