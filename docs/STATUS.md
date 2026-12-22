# Tk project status

Current checkpoint: **v0.9.163**. Checkpoint history lives in
[HISTORY.md](HISTORY.md) and in git; this file only describes the present.

## Working today (verified on Linux, interpreter and native)

- C11 bootstrap compiler (`src/tk.c`); `tk build` emits temporary C and
  invokes the host `cc`. The Tk-written driver (`compiler/driver.tk`,
  `build`/`check`/`--version`) compiles to ELF with no C/cc/as/ld and
  recompiles itself byte-identically (`make bootstrap`). Self-recompiling
  driver: yes. Fully independent toolchain: not yet.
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

- Methods, generics, match expressions; module namespaces/packages;
  `opt`/`res` as real types.
- Generic/nested arrays, maps, byte buffers, file handles, directories,
  recoverable file errors.
- Command-line arguments, environment, clocks, FFI.
- Self-hosting: lexer/parser/type checker/codegen are still the C bootstrap;
  no direct PE/ELF emission.
- Token-benchmark proof for the token-saving claim.
- Windows/MSYS2 verification.

## Known debt

- Bootstrap memory leaks on exit (small, short-lived process).
- `push` copies the array: quadratic token-array growth.
- ~110 deep-clean deletions still pending on GitHub (old docs and dead
  files removed locally, not yet bulk-deleted remotely).

