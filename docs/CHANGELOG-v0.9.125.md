# Tk v0.9.125 — Tk-written code generator, first stage

`compiler/codegen.tk` emits x86-64 Linux assembly directly from Tk
source. No C is generated and no C compiler is involved; the assembly
is assembled/linked with `as`/`ld` for now. Writing ELF executable
bytes directly is the next independence stage.

Subset: integer/boolean values, variables, assignment, if/els, whl,
for ranges with step/inclusive bounds, brk/cnt, ret (exit code), and
out(integer) via an emitted print routine using raw syscalls.

Proof: the sample program (loop sum, print, conditional print) is
compiled by Tk to assembly, assembled, linked and run; it prints
45 and 1 and exits 0. Wired into both test suites; the native suite
assembles and runs the generated program when as/ld are available.

Pipeline now: scanner, parser, type checker, interpreter and code
generator all exist in Tk. Remaining for independence: ELF/PE/Mach-O
writers, full language coverage in each stage, and the bootstrap
test where Tk compiles Tk.
