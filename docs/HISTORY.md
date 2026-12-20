# Tk development history

This file preserves the full checkpoint-by-checkpoint history that used to live in the README. For the current status, see the README.

---

# Tk — Token Programming Language

<p align="center"><img src="assets/logo.svg" alt="Tk logo" width="220"></p>

Tk is an AI-oriented, human-readable, statically typed programming language under development. **Current checkpoint: v0.9.104.** This release fixes two interpreter semantic defects: logical `&&` and `||` now short-circuit, and relational comparisons between integer values use exact signed 64-bit comparisons rather than conversion to `double`. Regression coverage runs in both interpreter and generated-native test targets. The GPL-3.0 license and copyright notice are included in every release archive. The active parser/type checker remain in the C bootstrap, and `tk build` still generates temporary C and invokes `cc`; this is not yet a self-hosted or independent native compiler.

Tk is an AI-oriented, human-readable, statically typed programming language under development. This v0.9.80 development checkpoint extends the pure-Tk bit-operation library with full-width signed-i64 shifts (logical and arithmetic right shift), cross-limb rotations, forward/reverse scans, parity, and bit reversal. Regression coverage checks all 64 one-hot bit positions, including limb boundaries and sign-bit behavior. These are arithmetic fallback routines, not native operator lowering. The project also retains a fixed-width inline byte-cell primitive: seven bytes packed into one signed i64, with checked get/set, append, insert, remove, prefix comparison, fill, reverse, search, lexicographic compare, copy, and byte sum. This is scalar-backed storage, not a dynamic byte buffer, heap allocator, source reader, or token vector. v0.9.41 added streaming-lexer operator recognition; v0.9.42 synchronized parser precedence contracts; v0.9.43 added bitwise operator type rules; v0.9.44–v0.9.45 introduced and hardened inline byte storage; v0.9.46–v0.9.50 expanded its operations and edge-case coverage; v0.9.51 completes the pure-Tk i64 bit-operation set. v0.9.52 adds exact signed and unsigned 64-bit comparison/equality helpers using two 32-bit limbs; this avoids floating-point precision loss inside those helpers, but does not fix the legacy compiler’s built-in relational operators, which still convert integers to double. v0.9.53 adds 64-bit bit-field extraction and replacement across limb boundaries, leading/trailing-zero counts, and a power-of-two bit-pattern predicate. Its new cross-limb tests also exposed and fixed a carry-mask defect in the existing 64-bit logical right shift. v0.9.54 adds canonical checked 64-bit field masks and signed field extraction with sign extension. v0.9.55 adds checked bit-range set, clear, toggle, any-set and all-set operations, including ranges spanning both 32-bit limbs. v0.9.56 adds exact limb-based wrapping i64 addition/subtraction, signed overflow detection, and unsigned carry/borrow queries. v0.9.57 adds 64x64-to-128 multiplication with low/high result halves and signed overflow detection. v0.9.58 adds unsigned 64-bit division/remainder with explicit zero-divisor validation. v0.9.59 adds signed division/remainder with truncation toward zero and explicit MIN/-1 overflow detection. v0.9.60 adds fast paths for small numerators, divisor one and powers of two, with exhaustive small-domain division/remainder tests. These are library helpers; built-in arithmetic operators are still handled by the legacy compiler. The compiler shipped here is still **Tk bootstrap v0.7.0**, a temporary C11 implementation; it is not self-hosted. New compiler components are tested Tk programs but are not yet wired into one complete lexer-to-parser-to-AST pipeline.

## Build on Windows (current bootstrap)

Install GCC and Make if needed:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc make
```

From the UCRT64 terminal, enter the extracted project directory:

```bash
cd /c/Users/X/Desktop/Tk-v0.9.104-GPL3
make
make test
```

The bootstrap compiler is `build/tk.exe`. The host C compiler (`cc`, supplied by the MinGW GCC package) is also used when building `.tke` programs.

## Commands

```sh
tk --version
tk keywords
tk keyword async
tk tokens <file.tk>
tk ast <file.tk>
tk check <file.tk>
tk run <file.tk>
tk build <file.tk>
tk build <file.tk> -o output.tke
```

In the extracted project, use `./build/tk.exe` on Windows/MSYS2 or `./build/tk` on Linux.

## Build a native `.tke` executable

```bash
./build/tk build examples/math.tk
./examples/math.tke
```

Or choose the output path:

```bash
./build/tk build examples/math.tk -o build/math.tke
./build/math.tke
```

A `.tke` file is a native executable for the host target. Windows builds produce PE executables; Linux builds produce ELF executables. The `.tke` extension does not make a Windows executable run on Linux. The program runs independently and does not need the Tk compiler or interpreter.

**Bootstrap detail:** v0.5 translates the supported Tk subset into temporary C, then invokes `cc` (GCC or Clang) to generate the native executable. This C backend is temporary; direct Tk-owned code generation and self-hosting are future milestones.

## Current native subset

- Typed functions and a zero-argument `main()`.
- `let` / `var`, primitive integer, float, boolean and string values.
- Arithmetic, comparisons, logical operators and unary operators.
- Function calls, `if` / `else`, blocks and `return`.
- `out(...)` and `print(...)` console output statements.
- String equality and inequality.

See `docs/NATIVE_BACKEND.md` for exact limitations. A 10-million-iteration dependency-heavy CPU benchmark is included at `bench/cpu_loop.tk`. Unsupported constructs should fail with `TK-B004`; they must not silently compile incorrectly.

## Compiler development status

Tk-written foundations now include an incremental lexer state machine, compact token descriptor layout, operator and precedence models, parser-control model, AST descriptor and graph-validation rules, token cursor model, parser-state model, and operator type rules. These are individually tested, but the complete source scanner, dynamic token storage, token-consuming parser, AST allocator, integrated type checker, IR, and Tk-native code generator are still unfinished.

The C11 bootstrap and GCC-based native backend are temporary legacy infrastructure. No new C feature implementation was added in this release.

## v0.9.21–v0.9.26 feature foundations

See `docs/RELEASE-v0.9.25.md` and `docs/design/CORE_FEATURES-v1.0.md` for the composite-type, loop-control, error, memory, capability, diagnostic and grammar foundations. The EBNF in `spec/TK-1.0.ebnf` is a proposed target grammar, not the current bootstrap grammar.


## v0.9.26 type layout foundation

See `docs/CHANGELOG-v0.9.26.md` and `docs/TYPE_LAYOUT-v0.9.26.md`. The Tk-written layout model verifies descriptor schemas, array/slice/struct/enum sizes and alignments, explicit alignment, tag widths and overflow. It is not yet integrated into the active parser or type checker.


## v0.9.36–v0.9.43 development checkpoints

The Tk-written operator registry and precedence contract define six bitwise operators while preserving the previous stable IDs. v0.9.37 adds `stdlib/bitops.tk`, a working pure-Tk arithmetic implementation of 32-bit AND/OR/XOR/NOT, shifts, bit tests, set and clear operations. v0.9.38 adds rotations, forward/reverse scans, parity, bit reversal, and tests every bit position. v0.9.39 adds signed 64-bit AND/OR/XOR/NOT, bit tests and population count using two 32-bit limbs. v0.9.40 adds 64-bit set/clear/toggle and checks all 64 one-hot positions. The active compiler still does not parse bitwise operator expressions or lower them to native CPU instructions; the library is a portable functional fallback, not a performance claim. See `docs/CHANGELOG-v0.9.36.md` through `docs/CHANGELOG-v0.9.40.md`.

### v0.9.44–v0.9.45

Adds an executable seven-byte inline storage primitive in `stdlib/bytecell.tk`, with checked access, append, insert, remove, and prefix comparison. This is a fixed-width scalar representation, not dynamic storage or a replacement for the future heap-backed byte buffer. Regression runs are included in `make test` and `make test-native`.


### v0.9.61–v0.9.65: unsigned 128-bit helper library

`stdlib/u128.tk` introduces a portable unsigned 128-bit value represented by `(high:i64, low:i64)`. It uses eight 16-bit limbs so intermediate arithmetic remains exactly representable in the current runtime. The library provides unsigned comparison, modulo-2^128 addition/subtraction with carry/borrow queries, logical shifts across the 64-bit boundary, bit test/set for positions 0–127, and the low 128 bits of 128×128 multiplication. `make test` and `make test-native` execute its regression suite. This is a pure-Tk helper library, not a native `u128` type, not dynamic indexed storage, and not integrated into the compiler's type checker or backend.


## v0.9.66–v0.9.70: 128-bit arithmetic expansion

The pure-Tk `stdlib/u128.tk` pair-based helper now includes 128-step unsigned division/remainder, signed two's-complement division/remainder (truncating toward zero), explicit signed minimum divided by negative one overflow detection, population count, leading/trailing zero counts, power-of-two detection, and saturating unsigned addition. The regression suite includes fixed boundary cases and deterministic reference vectors for unsigned and signed division. These are executable library helpers, not native `u128`/`i128` compiler types; the compiler's built-in operators and backend are unchanged.


## v0.9.71: 128-bit division fast paths

The unsigned 128-bit division helper now avoids the full restoring loop when the numerator is smaller than the divisor, when the divisor is one, or when the divisor is a power of two. Power-of-two division uses the existing 128-bit shift and subtraction helpers, including divisors at bit 127. The general 128-step restoring algorithm remains the correctness fallback. Added regression cases for division by one, 100/8, and a cross-word 2^32 divisor. This is a helper-library optimization, not a native compiler integer operation.


## v0.9.71–v0.9.75: 128-bit arithmetic and bit-scan improvements

This batch adds unsigned division fast paths for numerator smaller than divisor, divisor one, and power-of-two divisors; unsigned saturating subtraction; signed 128-bit saturating addition and subtraction; and limb-oriented population-count/leading-zero/trailing-zero scans. Saturating signed operations clamp to the exact signed 128-bit minimum or maximum. The zero-count and population-count implementations now iterate eight 16-bit limbs rather than repeatedly extracting each bit through the public bit-test path. Regression tests cover signed overflow boundaries, unsigned underflow, and power-of-two division across the 64-bit seam. These remain pair-based pure-Tk library helpers, not native compiler integer types or dynamic arrays.


## v0.9.76–v0.9.80: lexer byte classes and punctuation contract

This batch fixes omissions in the Tk-written streaming lexer contract: `^` and `~` are now classified as operator bytes, `[` and `]` as punctuation bytes, and `.` is emitted as member-access punctuation when encountered from the idle state (while remaining the decimal separator inside a number). The token and front-end tables now recognize dot and square brackets, with stable punctuation IDs appended after the existing seven IDs. The stream API exposes those punctuation IDs and explicitly classifies EOF: line comments may terminate at EOF, while unfinished strings, escapes, and block comments are errors. Regression tests cover the added byte classes, punctuation mapping, token emission/length, and EOF behavior.

This is a correction and completion of the existing Tk-written scanner foundation. It does **not** make the active C bootstrap read source through Tk, allocate token arrays, or integrate the stream scanner into the parser. Indexed arrays, dynamic token storage, Tk-native file input, and native bitwise operator parsing remain unfinished. The active compiler remains C bootstrap v0.7.0 and native `.tke` builds still use generated C plus the host compiler.


## v0.9.81–v0.9.85

Added `stdlib/utf8_stream.tk`, a pure-Tk incremental UTF-8 scalar validator. It consumes one caller-provided byte per call, keeps compact decoder state in an integer, decodes ASCII and valid 2/3/4-byte sequences, and rejects invalid lead/continuation bytes, overlong encodings, UTF-16 surrogate values, values above U+10FFFF, and truncated sequences. The module is tested by both interpreter and native `.tke` execution. This is a byte-processing primitive, not a file reader or dynamically allocated byte buffer.


## v0.9.86–v0.9.90: UTF-8 boundaries and token-record access

The incremental UTF-8 validator now has regression cases for the minimum and maximum valid scalar values in each encoded width, plus explicit reset and failure-state queries. A new `compiler/token_record.tk` module provides pure-Tk packing, field access, and source-span validation for the existing two-word (8-byte) token record contract: descriptor plus source-byte offset. Both modules run in interpreter and generated-native test paths. The record API operates on caller-held scalar words; it does not allocate, append, or index a token vector. Source-file input and active compiler lexer/parser integration remain unfinished.


## v0.9.91–v0.9.95: front-end contract and 1.0 release gate

Added `tests/frontend_contract.tk`, a cross-table regression oracle for all 22 stable operator IDs, token classes, punctuation IDs, and the 12-level precedence contract. It runs in both interpreter and generated-native test targets. Added `docs/V1.0-RELEASE-GATE.md`, which inventories the mandatory 1.0 capabilities and release checks. The gate explicitly reports **NOT READY**: the active parser/type checker/backend remain legacy; arrays, indexing, integrated composite types, IR, Tk-native file input and direct native code generation are not complete. The new test is a consistency test, not an integrated compiler feature.


## v0.9.97: first executable Tk-owned self-hosting frontend stage

Added `compiler/selfhost_lexer.tk`, an executable Tk implementation that scans a caller-provided packed ASCII source fragment and returns compact token records. It recognizes identifiers, integer literals, quoted strings with escaped-byte handling, line/block comments, punctuation, and one/two-character operators, skips whitespace/comments, and validates source bounds. The lexer is exercised by both `make test` and `make test-native`.

The same module now demonstrates a real sequential parser handoff for `identifier = integer ;`, including checked decimal conversion and overflow rejection. It consumes token records directly without allocating a token vector. This is a deliberately small self-hosting milestone, not a complete self-hosted compiler: input is limited to a seven-byte scalar cell, there is no file reader or token-vector allocation, parser/AST construction is not integrated, and the active compiler/backend remain the legacy C bootstrap.


## v0.9.98: Windows UCRT64 build and launch workflow

Added `tools/windows-ucrt64.sh` and the `make windows-ucrt64` target to check the MSYS2 UCRT64 environment, build `build/tk.exe`, run interpreter and generated-native regression suites, and assemble a runnable Windows source package. Added PowerShell wrappers (`tools/tk.ps1` and `tools/run-tke.ps1`) so users can invoke the bootstrap and launch a `.tke` by explicit path without relying on the extension being in `PATHEXT`. See `docs/WINDOWS-UCRT64.md` for setup and commands. This workflow has been syntax-checked and the project regression suites are run on Linux here; actual Windows/MSYS2 execution is still unverified. The bootstrap remains C11 and generated `.tke` files still require GCC.

## v0.9.99 — Tk-owned x86-64 instruction encoder

Added `compiler/win64_codegen.tk`, an executable Tk module that encodes `mov eax, imm32; ret` as six little-endian machine-code bytes. Interpreter and generated-native regression targets verify the emitted bytes and boundary cases. This is a narrow instruction-encoding milestone only: the active parser/type checker and full backend remain the C bootstrap, and native `.tke` builds still generate C and invoke `cc`. Windows PE/COFF writing, source-file I/O and full self-hosting are not implemented.

## v0.9.101: Windows verification and status-string split

`project/status.tks` now reports the verified Windows 11 / MSYS2 UCRT64 Makefile build, interpreter/native regression targets, and generated status executable. The long project history is emitted as `NOTE_0966_0980`, `NOTE_0981_0995`, and `NOTE_0996_09100`, each safely below 4,000 characters. This does not claim that the compiler is independent of MSYS2/GCC or that the Win64 instruction encoder produces a PE executable. See `docs/CHANGELOG-v0.9.101.md`.


## v0.9.103: canonical grammar and vocabulary registry

Synchronized the proposed Tk 1.0 EBNF with the compact canonical spellings in `vocab/core.tkv`. The Tk-written `compiler/front_end_tables.tk` is now the sole lexeme-to-ID registry: 27 keywords, 30 operators, and 11 punctuation/wildcard entries. Existing operator IDs 1–22 and punctuation IDs 1–10 remain stable; operator IDs 23–30 cover compound assignment, range operators, and the match arm separator, while punctuation ID 11 is the `_` match wildcard. `compiler/token_model.tk` now describes token kinds only. Redundant keyword and cross-table lexeme registries were removed.

This remains specification/registry work, not active parser support: the C bootstrap still uses its legacy long spellings and does not implement the complete Tk 1.0 grammar. Dynamic heap storage, Tk-native file I/O, integrated parsing, and standalone PE/ELF emission remain unfinished. See `docs/CHANGELOG-v0.9.103.md`.

## License

Copyright (C) 2026 elvasi

Tk is free software licensed under the GNU General Public License v3.0. See the [LICENSE](LICENSE) file for the full text. Modified versions that are distributed must remain under GPL-3.0 with source code available and copyright notices preserved.


## v0.9.104 interpreter correctness

The interpreter evaluates `&&` and `||` left-to-right with short-circuit behavior: the right operand is not evaluated when the left operand determines the result. Integer relational comparisons (`<`, `<=`, `>`, `>=`) compare signed 64-bit integer values directly when neither operand is a float, preserving distinctions above 2^53. Mixed or floating-point comparisons continue to use floating-point semantics. Regression test: `tests/interpreter_semantics_104.tk`.
