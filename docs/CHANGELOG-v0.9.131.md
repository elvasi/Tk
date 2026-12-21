# Tk v0.9.131 — structs, enums, match in native codegen

Native codegen now: struct declarations, literals, field access and
assignment (including field index assignment), enum construction
with payloads, and mtc match with payload binding and wildcard.
Structs/enums are heap values via the mmap allocator.

Proof ELF adds: 4 (p.x after p.x=p.x+1), 4 (p.y), 5 (match Circle
payload). Same in interpreter and native paths.

Remaining for independence: file I/O and modules in native codegen,
widening checker/interpreter, then bootstrap test Tk compiles Tk.
