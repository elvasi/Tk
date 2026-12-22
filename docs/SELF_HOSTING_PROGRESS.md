# Tk self-hosting progress

Current checkpoint: **v0.9.165**. The Tk-written scanner, parser, type
checker stage 6 and native codegen compile the driver byte-identically
(`make bootstrap`). Tk is not fully independent yet: the C11 bootstrap
in `src/tk.c` is still the first-build and reference path until release
binaries are published.

## Tk-written pieces that run today

- `compiler/file_scanner.tk` — whole-file scanner: reads real files with
  `fs.read`, stores packed tokens in a Tk array, classifies
  identifiers/keywords/types, recognises range operators, and scans its own
  source with zero error tokens (interpreter and native).
- `tools/gen_keywords.tk`, `tools/gen_compact_aliases.tk` — generate compiler
  tables included by the bootstrap (`make gen`).
- Compiler model components under `compiler/*.tk` and libraries under
  `stdlib/*.tk`, regression-tested by `make test` / `make test-native`.

## Still required for independence

1. Scanner keyword IDs.
3. Tk-written parser and type checker consuming the scanner token array.
4. Capacity-aware array growth (current `push` copies: quadratic).
5. Tk code generator emitting executables without generated C / host `cc`.
6. Bootstrap-equivalence tests: Tk compiles Tk, output matches.

