# Tk self-hosting progress

Current checkpoint: **v0.9.112**. Tk is not independent yet: the active
lexer/parser/type checker/code generator are the C11 bootstrap in `src/tk.c`,
and `tk build` emits temporary C and invokes the host `cc`.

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

1. Scanner line/column diagnostics and keyword IDs.
2. Module loading so Tk-written components can be imported, not copied.
3. Tk-written parser and type checker consuming the scanner token array.
4. Capacity-aware array growth (current `push` copies: quadratic).
5. Tk code generator emitting executables without generated C / host `cc`.
6. Bootstrap-equivalence tests: Tk compiles Tk, output matches.
