# Tk project status

Current checkpoint: **v0.9.165**. Checkpoint history lives in
[HISTORY.md](HISTORY.md) and in git; this file only describes the present.

## Working today (verified on Linux, interpreter and native)

- Tk-written driver (`compiler/driver.tk`): scanner, parser, type
  checker stage 6, native codegen and ELF/PE/Mach-O/ARM64 writers in Tk.
  It compiles itself byte-identically (`make bootstrap`) and builds
  programs with no C/cc/as/ld. The C11 bootstrap (`src/tk.c`, 777 lines)
  remains for the first build and as reference interpreter/test runner.
  Fully independent toolchain: not yet, until release binaries publish.
- Compact canonical spellings `els`, `whl`, `ret`, `brk`, `cnt`, `bol`, `v0d`
  in examples and stdlib, alongside legacy long forms (`return`,
  `else`, `while`, ...) that the compiler and tests still use.
- Narrow integer types `i8`/`i16`/`i32`/`u8`/`u16`/`u32` are
  range-checked on declaration, assignment, parameters, returns and
  struct-field stores in native x86-64, ARM64, the Tk interpreter,
  the C reference and generated C (`make trap-test`,
  `tests/narrow_ints.tk`). Array elements, enum payloads and match
  bindings are untyped and not narrow-checked yet.
- Typed functions, `let`/`var`, int/float/bool/str values, string
  concatenation and equality, overflow-trapping integer arithmetic.
- Integer arrays: literals, indexing, `len`, printing, index assignment,
  `push`, bounds checking. `out(array/struct/enum)` prints the value
  (`[1, 2]`, `Point{x: 1}`, `Shape.Circle(5)`) in native and the Tk
  interpreter, matching the C reference; it used to print a raw
  pointer natively and `0`/the type name in the interpreter.
  `out(...)` also prints `bol` as `true`/`false`, arguments
  space-separated on one line and `out()` as a blank line in
  native, interpreter, ARM64 and assembly codegen, matching the
  C reference (`tests/out_bool_multi.tk`).
- Text file I/O: `fs.read`, `fs.write`, `fs.exists`, string byte
  length/indexing, UTF-8 validation on read.
- Tk-written whole-file scanner (`compiler/file_scanner.tk`) that reads real
  files, stores packed tokens in a Tk array, classifies
  identifiers/keywords/types, and scans its own source with zero error tokens.
- Tk-generated compiler tables: compact aliases and the 100-keyword registry
  (`make gen`).
- `make test` (85 PASS), `make test-native` (79 PASS), `tk suite`
  (147 PASS), `make trap-test` (26 cases), ARM64 emulator tests
  (54 PASS), fuzz differential (60 programs) and Tk-interpreter
  differential (52 match / 0 diff) pass. 20,866 Tk lines in 241
  files, 96.1% of Tk+C; 19 stdlib modules including base64 and hex.
  Lexical block scope works in every backend; Windows clean
  build/run/test are laptop-verified (2026-12-24), Winsock stage 1
  is still unrun on Windows.

## Not implemented yet

- Methods, generic structs, module namespaces, network package registry.
- Full type inference in the Tk type checker (stage 6 checks are
  structural plus literal/variable typing, not complete inference).
- Window graphics, TLS, GPU tensors, clocks, FFI.
- Published GitHub Release binaries (pack prepared locally by
  `tools/release.sh`; publishing is a manual step, see
  [RELEASING.md](RELEASING.md); `release/` in git has only notes and
  checksums); Windows Winsock run on the laptop (clean build
  laptop-verified 2026-12-24, commit `7516010`);
  macOS and ARM64 runs on real hardware.

## Known debt

- Bootstrap memory leaks on exit (small, short-lived process).
- Memory is arena-based; per-object free is missing.
- Some library files still fail `tk check` (no `fn main`, flat
  variable-type table false positives); see docs/PROGRESS.md.

