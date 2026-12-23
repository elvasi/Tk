# Tk OS (unnamed, by elvasi's choice)

Final stage of the Tk vision.

- `boot.tk` — stage 0 boot message/checks program.
- `boot_sector.tk` — stage 1: 512-byte BIOS boot sector printing
  "Tk OS stage 1" (signature + disassembly verified).
- `boot_sector2.tk` — stage 2: loader reads sector 2 kernel stub
  via int 0x13 to 0x7e00 and jumps; 1024-byte image.
- `boot_sector3.tk` — stage 3: kernel stub prints a prompt,
  echoes keyboard keys (int 0x16/int 0x10) until Enter, prints a
  done line and hangs.
- `tools/boot_emulate.py` executes the actual image bytes
  (real-mode subset + BIOS int 0x10/0x13/0x16, scripted keys);
  `make boot-test` verifies stage 2 and stage 3 end to end.
  Honest limit: this is a small custom emulator plus objdump
  disassembly, not qemu or real hardware (neither available).
- `KERNEL_DESIGN.md` — boot chain and next stages.

No name yet. Do not name it.
