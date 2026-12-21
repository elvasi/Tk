# Tk v0.9.132 — file I/O in native codegen

Native codegen now: fs.write, fs.read, fs.exists, fs.write_bytes,
fs.read_bytes via raw Linux syscalls (open/read/write/access/close).
fs.read allocates a 64KiB buffer; write_bytes stops at a NUL byte in
this subset.

Proof ELF adds: 1 (write ok), "hello fs", 8 (len), 1 (exists),
1 (write_bytes ok), 3 (raw len), 65, 67. Same both paths.

Remaining: modules in native codegen, str.* tools, const, string
concatenation, then bootstrap test Tk compiles Tk.
