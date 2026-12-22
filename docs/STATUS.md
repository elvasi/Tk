# Tk project status

Current checkpoint: **v0.9.164**. Checkpoint history lives in
[HISTORY.md](HISTORY.md) and in git; this file only describes the present.

## Working today (verified on Linux, interpreter and native)

- Tk-written driver (`compiler/driver.tk`): scanner, parser, type
  checker stage 6, native codegen and ELF/PE/Mach-O/ARM64 writers in Tk.
  It compiles itself byte-identically (`make bootstrap`) and builds
  programs with no C/cc/as/ld. The C11 bootstrap (`src/tk.c`, 646 lines)
  remains for the first build and as reference interpreter/test runner.
  Fully independent toolchain: not yet, until release binaries publish.
- Compact canonical spellings `els`, `whl`, `ret`, `brk`, `cnt`, `bol`, `v0d`
  alongside legacy long forms.
- Typed functions, `let`/`var`, int/float/bool/str values, string
  concatenation and equality, overflow-trapping integer arithmetic.
- Integer arrays: literals, indexing, `len`, printing, index assignment,
  `push`, bounds checking.
- Text file I/O: `fs.read`, `fs.write`, `fs.exists`, string byte
  length/indexing, UTF-8 validation on read.
- Tk-written whole-file scanner (`compiler/file_scanner.tk`) that reads real
  files, stores packed tokens in a Tk array, classifies
  identifiers/keywords/types, and scans its own source with zero error tokens.
- Tk-generated compiler tables: compact aliases and the 100-keyword registry
  (`make gen`).
- `make test` and `make test-native` pass.

## Not implemented yet

- Methods, generic structs, module namespaces, network package registry.
- Full type inference in the Tk type checker (stage 6 checks are
  structural plus literal/variable typing, not complete inference).
- Window graphics, TLS, GPU tensors, clocks, FFI.
- Published GitHub Release binaries; Windows clean-build laptop proof;
  macOS and ARM64 runs on real hardware.

## Known debt

- Bootstrap memory leaks on exit (small, short-lived process).
- Memory is arena-based; per-object free is missing.
- Some library files still fail `tk check` (no `fn main`, flat
  variable-type table false positives); see docs/PROGRESS.md.

