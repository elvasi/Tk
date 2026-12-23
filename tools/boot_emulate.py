#!/usr/bin/env python3
"""Tiny x86 real-mode emulator for the Tk OS boot images.

Executes only the instruction subset the Tk boot sectors use
(cli, xor/mov register loads, lodsb, test/cmp, short/near jumps)
and services the BIOS interrupts they call:

  int 0x10 AH=0x0E  teletype print of AL (captured to stdout)
  int 0x13 AH=0x02  read sectors from the disk image into ES:BX
  int 0x16 AH=0x00  wait for key; keys come from --keys, Enter ends

This is a verification tool, not a PC emulator: no qemu/BIOS is
available on the development machine, so boot images are proven by
executing their actual bytes here plus objdump disassembly. It does
not prove the image boots on real hardware or a full BIOS.

Usage: boot_emulate.py IMAGE [--keys TEXT]
Exit 0 when the image reaches its hang loop (jmp $ / hlt) after
running; exit 1 on an unsupported instruction or step overflow.
"""
import sys

MEM = 1 << 20


class Boot:
    def __init__(self, image, keys):
        self.mem = bytearray(MEM)
        self.image = image
        self.mem[0x7C00:0x7C00 + 512] = image[:512]
        self.ax = self.bx = self.cx = self.si = self.di = 0
        self.dx = 0x0080  # dl = boot drive, as BIOS leaves it
        self.sp = 0x7C00
        self.ds = self.es = self.ss = 0
        self.ip = 0x7C00
        self.zf = False
        self.cf = False
        self.keys = list(keys)
        self.out = []
        self.halted = False

    def phys(self, seg, off):
        return ((seg << 4) + off) & (MEM - 1)

    def fetch8(self):
        v = self.mem[self.ip]
        self.ip = (self.ip + 1) & 0xFFFF
        return v

    def fetch16(self):
        lo = self.fetch8()
        return lo | (self.fetch8() << 8)

    def rel8(self):
        v = self.fetch8()
        return v - 256 if v >= 128 else v

    def set_al(self, v):
        self.ax = (self.ax & 0xFF00) | (v & 0xFF)

    def bios(self, num):
        ah = (self.ax >> 8) & 0xFF
        al = self.ax & 0xFF
        if num == 0x10 and ah == 0x0E:
            self.out.append(chr(al))
        elif num == 0x13 and ah == 0x02:
            count = al
            cyl = (self.cx >> 8) & 0xFF
            sector = self.cx & 0x3F
            head = (self.dx >> 8) & 0xFF
            # 18 sectors/track, 2 heads: enough for our images.
            lba = ((cyl * 2) + head) * 18 + (sector - 1)
            src = lba * 512
            dst = self.phys(self.es, self.bx)
            data = self.image[src:src + count * 512]
            self.mem[dst:dst + len(data)] = data
            self.cf = len(data) < count * 512
            self.set_al(count if not self.cf else 0)
        elif num == 0x16 and ah == 0x00:
            if not self.keys:
                self.halted = True  # waiting for a key forever
                return
            ch = self.keys.pop(0)
            self.ax = ord(ch) & 0xFF  # ah = scancode 0, al = ascii
        else:
            raise RuntimeError(f"unsupported BIOS int {num:#x} ah={ah:#x}")

    def step(self):
        op = self.fetch8()
        if op == 0xFA or op == 0xFC:  # cli / cld
            pass
        elif op == 0xF4:  # hlt
            self.halted = True
        elif op == 0x31:  # xor r/m16, r16 (only ax,ax used)
            modrm = self.fetch8()
            if modrm != 0xC0:
                raise RuntimeError(f"unsupported xor modrm {modrm:#x}")
            self.ax = 0
            self.zf = True
            self.cf = False
        elif op == 0x8E:  # mov seg, ax
            modrm = self.fetch8()
            seg = {0xD8: "ds", 0xC0: "es", 0xD0: "ss"}.get(modrm)
            if seg is None:
                raise RuntimeError(f"unsupported mov seg modrm {modrm:#x}")
            setattr(self, seg, self.ax)
        elif op == 0xBC:
            self.sp = self.fetch16()
        elif op == 0xBE:
            self.si = self.fetch16()
        elif op == 0xBB:
            self.bx = self.fetch16()
        elif op in (0xB0, 0xB1, 0xB2, 0xB4, 0xB5, 0xB6):
            imm = self.fetch8()
            if op == 0xB0:
                self.set_al(imm)
            elif op == 0xB4:
                self.ax = (self.ax & 0xFF) | (imm << 8)
            elif op == 0xB1:
                self.cx = (self.cx & 0xFF00) | imm
            elif op == 0xB5:
                self.cx = (self.cx & 0xFF) | (imm << 8)
            elif op == 0xB2:
                self.dx = (self.dx & 0xFF00) | imm
            else:
                self.dx = (self.dx & 0xFF) | (imm << 8)
        elif op == 0xAC:  # lodsb
            self.set_al(self.mem[self.phys(self.ds, self.si)])
            self.si = (self.si + 1) & 0xFFFF
        elif op == 0x84:  # test al, al
            modrm = self.fetch8()
            if modrm != 0xC0:
                raise RuntimeError(f"unsupported test modrm {modrm:#x}")
            self.zf = (self.ax & 0xFF) == 0
            self.cf = False
        elif op == 0x3C:  # cmp al, imm8
            imm = self.fetch8()
            al = self.ax & 0xFF
            self.zf = al == imm
            self.cf = al < imm
        elif op == 0x74:  # jz rel8
            rel = self.rel8()
            if self.zf:
                self.ip = (self.ip + rel) & 0xFFFF
        elif op == 0x72:  # jc rel8
            rel = self.rel8()
            if self.cf:
                self.ip = (self.ip + rel) & 0xFFFF
        elif op == 0xEB:  # jmp rel8
            rel = self.rel8()
            if rel == -2:
                self.halted = True  # jmp $ hang loop
            self.ip = (self.ip + rel) & 0xFFFF
        elif op == 0xE9:  # jmp rel16
            rel = self.fetch16()
            if rel >= 0x8000:
                rel -= 0x10000
            self.ip = (self.ip + rel) & 0xFFFF
        elif op == 0xCD:  # int imm8
            self.bios(self.fetch8())
        else:
            raise RuntimeError(f"unsupported opcode {op:#x} at {self.ip - 1:#x}")

    def run(self, limit=1000000):
        for _ in range(limit):
            if self.halted:
                return True
            self.step()
        return False


def main():
    args = sys.argv[1:]
    keys = ""
    if "--keys" in args:
        i = args.index("--keys")
        keys = args[i + 1].replace("\\r", "\r").replace("\\n", "\n")
        del args[i:i + 2]
    if len(args) != 1:
        print(__doc__)
        return 2
    image = open(args[0], "rb").read()
    if len(image) < 512 or image[510:512] != b"\x55\xaa":
        print("FAIL: no boot signature")
        return 1
    boot = Boot(image, keys)
    try:
        ok = boot.run()
    except RuntimeError as e:
        sys.stdout.write("".join(boot.out))
        print(f"\nFAIL: {e}")
        return 1
    sys.stdout.write("".join(boot.out))
    if not ok:
        print("\nFAIL: step limit")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
