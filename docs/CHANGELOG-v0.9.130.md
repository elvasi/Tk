# Tk v0.9.130 — arrays in native codegen

Native codegen arrays: heap allocation via mmap syscall, literals,
indexing, index assignment, len, push (copying), for x in xs.
Array layout: [len, items...] of 64-bit values.

Proof ELF prints: 45, 55, 42, "Tk strings work", 15, 84, 4 (len),
99 (xs[1] after assignment), 40 (pushed), 179 (for-sum), 1.
Same in interpreter and native paths.

Next: structs/enums/match and file I/O in native codegen, modules,
then the bootstrap test where Tk compiles Tk.
