# Tk v0.9.134 — Bootstrap: Tk compiles Tk

The bootstrap test passes. Tk now compiles its own compiler.

- `compiler/driver.tk`: compiler driver written in Tk. Reads the input
  path from `build/tk_input_path.txt`, writes `build/tk_output` (ELF).
- Stage 1: driver compiled by Tk native codegen (run once through the
  C bootstrap). Stage 2: stage 1 compiles the driver again, alone —
  no C, no cc, no assembler, no linker.
- Stage 1 and stage 2 are **byte-identical** (96,023 bytes,
  SHA-256 7cb55276383df832936475b8243eec79b4c498ca5f0e3d1227dadd4598271750).
  Stage 3, produced by stage 2, is identical again.
- Run it: `make bootstrap` (about a minute; the compiler is not fast yet).

Fixes found by the bootstrap test:

- Capacity-aware arrays everywhere: interpreter, C backend, and native
  codegen (`[len, cap, items...]`, doubling growth). `push` is no
  longer quadratic.
- Native codegen: string equality (`==`/`!=` on strings), multi-argument
  `out`, field types (`len(g.tokens)`), struct fields past byte 127
  (disp32), array literals past 15 items, for-loop limit past slot 15,
  forward declarations no longer emit a prologue, function lookup finds
  the definition not the declaration, negative imm32/rel32 encoding.
- Native file I/O is binary-safe: `fs.write_bytes`/`fs.read_bytes` no
  longer stop at NUL bytes. `fs.read` buffer raised.
- Struct fields named with keyword words (`label`, `err`) renamed in
  the compiler (`label_id`, `err_id`); the scanner classifies them as
  keywords, so they were silently dropped from the field registry.
- Stack frame raised to 64 KiB per function.

Still true: the C bootstrap remains for `tk run`/`tk check` and the
first stage; deleting `src/tk.c` needs the driver to also check/run
programs and a release binary. Independence is proven for compiling,
not yet for the whole toolchain.
