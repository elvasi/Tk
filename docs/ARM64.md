# ARM64 target — stage 1

`tk build hello.tk hello.arm` writes a real ARM64 (AArch64) Linux ELF
executable, hand-encoded in Tk (`compiler/arm64_writer.tk`): no
assembler, no linker, no C.

Verified 2026-12-22: `file` reports ELF 64-bit ARM aarch64, e_machine
183, entry 0x400078; disassembly shows mov x8,#64 (write), mov x0,#1,
adr x1,message, mov x2,#11, svc #0, mov x8,#93 (exit), mov x0,#0, svc #0.

Stage 1 subset: `out("literal")`, `out(name)` for a string-literal
binding, `out(integer)`, `ret`/`return` exit code. Loops, if, match,
modules, structs, enums and calls are rejected, not silently dropped.

Not yet: run on ARM hardware or qemu (none available here), full
native codegen for ARM64, Android/iOS/console packaging. ARM64 is the
bridge to phones, modern Macs and ARM consoles; consoles also need
official dev kits and platform approval.
