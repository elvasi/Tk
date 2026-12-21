# Tk v0.9.127 — Tk source to ELF, no external tools

compiler/native_codegen.tk encodes x86-64 machine-code bytes directly
in Tk (expressions, variables, if/els, whl, for, brk/cnt, ret,
out(integer), label fixups) and feeds them to the Tk ELF writer.

Proof: a Tk sample summing 0..10 compiles to 346 bytes of machine
code inside a 466-byte ELF, runs, prints 45 and 1, exits 0 — with no
C, no assembler and no linker in the path. Same in interpreter and
native paths; both suites execute the produced ELF.

Next: user functions, strings and arrays in native codegen, then the
bootstrap test where Tk compiles Tk.
