# Kernel design (stage 3, unnamed OS)

## Boot chain today
1. BIOS loads sector 1 at 0x7c00, dl = boot drive.
2. `boot_sector2.tk` loader: sets ds/es/ss=0, sp=0x7c00, prints,
   int 0x13 AH=02 reads CHS 0,0,2 to 0x7e00, jumps there.
3. Sector 2 kernel stub prints and hangs (stage 2), or prints a
   prompt and echoes keyboard keys until Enter (stage 3,
   `boot_sector3.tk`). 1024-byte images, verified by executing
   the bytes in `tools/boot_emulate.py` (`make boot-test`) plus
   objdump disassembly. NOT booted in qemu or on hardware yet
   (neither available here); the custom emulator covers only the
   instruction/BIOS subset these images use.

## Next stages
- Stage 3.5: boot in qemu when available, read more sectors
  (LBA via int 0x13 AH=42 when available), multi-sector kernel.
- Stage 4: protected/long mode switch, GDT, paging identity map,
  VGA text driver, PS/2 keyboard, timer tick.
- Stage 5: Tk runtime on bare metal: arena over physical memory,
  no libc; compiler emits kernel image directly (.tke -> flat).
- Drivers/filesystem/network only after the above is verified.

Rules: every stage verified by disassembly or emulator before
claiming it boots. OS stays unnamed by elvasi's choice.
