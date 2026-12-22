# Tk OS (unnamed, by elvasi's choice)

Final stage of the Tk vision.

- `boot.tk` — stage 0 boot message/checks program.
- `boot_sector.tk` — stage 1: 512-byte BIOS boot sector printing
  "Tk OS stage 1" (signature + disassembly verified).
- `boot_sector2.tk` — stage 2: loader reads sector 2 kernel stub
  via int 0x13 to 0x7e00 and jumps; 1024-byte image,
  disassembly verified, not emulator-booted yet.
- `KERNEL_DESIGN.md` — boot chain and next stages.

No name yet. Do not name it.
