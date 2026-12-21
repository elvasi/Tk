# Tk v0.9.150 — Mach-O writer, macOS target stage 1

- compiler/macho_writer.tk: Mach-O 64 x86_64 executable writer
  (__TEXT segment, LC_UNIXTHREAD entry), verified by `file`.
- Driver: output ending `.mac` builds a Mach-O executable.
- macOS runtime stage 1: write/exit/mmap syscall numbers
  (0x2000004 / 0x2000001 / 0x20000c5) in print/exit/alloc.
- Not run on macOS (none available); fs/argv/env/input still use
  Linux syscall numbers on the mac target.
- Bootstrap byte-identical, suites pass.
