# Tk v0.9.126 — byte I/O and Tk-written ELF writer

Language: `fs.write_bytes(path, bytes)` and `fs.read_bytes(path)`
(byte arrays) in interpreter, type checker and native backend.

`compiler/elf_writer.tk` writes a complete x86-64 Linux ELF
executable byte by byte in Tk: ELF64 header, one PT_LOAD program
header, hand-encoded machine code using raw write/exit syscalls.
No assembler, no linker, no C.

Proof: the generated 169-byte executable is recognised by `file` as
ELF 64-bit x86-64, runs, prints `Tk ELF` and exits 0, in both
interpreter and native paths. Wired into both suites; the native
suite executes the Tk-written ELF.

Next: feed compiler/codegen.tk output into the ELF writer so Tk
source becomes an executable with no external tools at all.
