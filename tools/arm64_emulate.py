#!/usr/bin/env python3
"""Tiny AArch64 emulator for Tk's ARM64 stage 4 subset.

This is a verification aid, not a claim of running on ARM hardware:
it decodes only the instructions compiler/arm64_writer.tk emits,
executes write/exit syscalls, and prints program output. Use it to
differential-test .arm output against the native build until real
ARM hardware or qemu is available.

Usage: python3 tools/arm64_emulate.py program.arm [--disasm]
Exit code is the emulated program's exit code.
"""
import struct
import sys

MASK64 = (1 << 64) - 1


def sx(value, bits):
    return value - (1 << bits) if value >> (bits - 1) else value


class Emu:
    def __init__(self, data):
        self.mem = bytearray(1 << 20)
        if data[:4] == struct.pack("<I", 0xFEEDFACF):
            # ARM64 Mach-O stage 1: __TEXT segment + LC_MAIN.
            if struct.unpack_from("<I", data, 4)[0] != 0x0100000C:
                raise ValueError("not an ARM64 Mach-O")
            ncmds = struct.unpack_from("<I", data, 16)[0]
            off = 32
            self.base = None
            entryoff = None
            for _ in range(ncmds):
                cmd, cmdsize = struct.unpack_from("<II", data, off)
                if cmd == 0x19:  # LC_SEGMENT_64
                    vmaddr, _, fileoff, filesz = struct.unpack_from("<QQQQ", data, off + 24)
                    self.base = vmaddr
                    self.mem[:filesz] = data[fileoff:fileoff + filesz]
                elif cmd == 0x80000028:  # LC_MAIN
                    entryoff = struct.unpack_from("<Q", data, off + 8)[0]
                off += cmdsize
            if self.base is None or entryoff is None:
                raise ValueError("Mach-O missing segment or LC_MAIN")
            self.entry = self.base + entryoff
        elif data[:4] == b"\x7fELF" and data[18:20] == struct.pack("<H", 183):
            self.entry = struct.unpack_from("<Q", data, 24)[0]
            phoff = struct.unpack_from("<Q", data, 32)[0]
            p_offset, p_vaddr, _, p_filesz = struct.unpack_from("<QQQQ", data, phoff + 8)
            self.base = p_vaddr
            self.mem[:p_filesz] = data[p_offset:p_offset + p_filesz]
        else:
            raise ValueError("not an AArch64 ELF or Mach-O")
        self.regs = [0] * 31
        self.sp = self.base + len(self.mem) - 16
        self.pc = self.entry
        self.z = self.n = self.c = self.v = False
        self.out = bytearray()
        self.exit_code = None
        self.trace = []

    def read(self, addr, size):
        off = addr - self.base
        return bytes(self.mem[off:off + size])

    def write(self, addr, blob):
        off = addr - self.base
        self.mem[off:off + len(blob)] = blob

    def get(self, reg, sp_ok=False):
        if reg == 31:
            return self.sp if sp_ok else 0
        return self.regs[reg]

    def set(self, reg, value, sp_ok=False):
        value &= MASK64
        if reg == 31:
            if sp_ok:
                self.sp = value
        else:
            self.regs[reg] = value

    def cond(self, cond):
        return {
            0: self.z, 1: not self.z,
            10: self.n == self.v, 11: self.n != self.v,
            12: not self.z and self.n == self.v,
            13: self.z or self.n != self.v,
            2: self.c, 3: not self.c,
            4: self.n, 5: not self.n,
            6: self.v, 7: not self.v,
            8: self.c and not self.z, 9: not self.c or self.z,
        }[cond]

    def set_flags_sub(self, a, b):
        result = (a - b) & MASK64
        self.z = result == 0
        self.n = bool(result >> 63)
        self.c = a >= b
        self.v = bool(((a ^ b) & (a ^ result)) >> 63)

    def step(self):
        word = struct.unpack("<I", self.read(self.pc, 4))[0]
        pc = self.pc
        self.pc += 4
        rd, rn, rm = word & 31, (word >> 5) & 31, (word >> 16) & 31
        name = None
        if word & 0xFF000000 == 0xD2000000 or word & 0xFF000000 == 0xF2000000:
            # movz / movk (64-bit, hw shift)
            imm = ((word >> 5) & 0xFFFF) << (((word >> 21) & 3) * 16)
            if word & 0xFF000000 == 0xD2000000:
                self.set(rd, imm)
                name = f"movz x{rd}, #{imm}"
            else:
                keep = MASK64 ^ (0xFFFF << (((word >> 21) & 3) * 16))
                self.set(rd, (self.get(rd) & keep) | imm)
                name = f"movk x{rd}, #{imm}"
        elif word & 0xFF000000 == 0x92000000:
            imm = ((word >> 5) & 0xFFFF) << (((word >> 21) & 3) * 16)
            self.set(rd, ~imm)
            name = f"movn x{rd}, #{imm}"
        elif word & 0x1F000000 == 0x10000000:
            imm = sx(((word >> 5) & 0x7FFFF) << 2 | (word >> 29) & 3, 21)
            self.set(rd, pc + imm)
            name = f"adr x{rd}, {pc + imm:#x}"
        elif word & 0x7C000000 == 0x14000000:
            imm = sx(word & 0x3FFFFFF, 26) * 4
            if word >> 31:
                self.regs[30] = self.pc
                name = f"bl {pc + imm:#x}"
            else:
                name = f"b {pc + imm:#x}"
            self.pc = pc + imm
        elif word & 0xFF000010 == 0x54000000:
            imm = sx((word >> 5) & 0x7FFFF, 19) * 4
            cond = word & 15
            name = f"b.cond{cond} {pc + imm:#x}"
            if self.cond(cond):
                self.pc = pc + imm
        elif word & 0x7F000000 == 0x34000000:
            imm = sx((word >> 5) & 0x7FFFF, 19) * 4
            name = f"cbz x{rd}, {pc + imm:#x}"
            if self.get(rd) == 0:
                self.pc = pc + imm
        elif word == 0xD65F03C0:
            self.pc = self.regs[30]
            name = "ret"
        elif word in (0xD4000001, 0xD4001001):
            if word == 0xD4001001:  # macOS svc #0x80, number in x16
                num = {4: 64, 1: 93}.get(self.regs[16], -1)
            else:
                num = self.regs[8]
            if num == 64:
                self.out += self.read(self.regs[1], self.regs[2])
                self.regs[0] = self.regs[2]
                name = "svc write"
            elif num == 93:
                self.exit_code = self.regs[0] & 0xFF
                name = f"svc exit({self.exit_code})"
            else:
                raise ValueError(f"unknown syscall {num} at {pc:#x}")
        elif word & 0xFFC00000 in (0x91000000, 0xD1000000, 0xF1000000):
            imm = (word >> 10) & 0xFFF
            a = self.get(rn, sp_ok=True)
            if word & 0xFFC00000 == 0x91000000:
                self.set(rd, a + imm, sp_ok=True)
                name = f"add x{rd}, x{rn}, #{imm}"
            elif word & 0xFFC00000 == 0xD1000000:
                self.set(rd, a - imm, sp_ok=True)
                name = f"sub x{rd}, x{rn}, #{imm}"
            else:
                self.set_flags_sub(a, imm)
                name = f"cmp x{rn}, #{imm}"
        elif word & 0xFFE00C00 in (0xF8400000, 0xF8000000):
            # ldur/stur x, [x29, #imm9] (function frame locals)
            imm = sx((word >> 12) & 0x1FF, 9)
            addr = self.get(rn, sp_ok=True) + imm
            if word & 0xFFE00C00 == 0xF8400000:
                self.set(rd, struct.unpack("<Q", self.read(addr, 8))[0])
                name = f"ldur x{rd}, [x{rn}, #{imm}]"
            else:
                self.write(addr, struct.pack("<Q", self.get(rd)))
                name = f"stur x{rd}, [x{rn}, #{imm}]"
        elif word & 0xFFC00000 in (0xA9800000, 0xA8C00000):
            # stp pre-index / ldp post-index (frame save/restore)
            imm = sx((word >> 15) & 0x7F, 7) * 8
            rt2 = (word >> 10) & 31
            if word & 0xFFC00000 == 0xA9800000:
                addr = self.get(rn, sp_ok=True) + imm
                self.write(addr, struct.pack("<Q", self.get(rd)))
                self.write(addr + 8, struct.pack("<Q", self.get(rt2)))
                self.set(rn, addr, sp_ok=True)
                name = f"stp x{rd}, x{rt2}, [x{rn}, #{imm}]!"
            else:
                addr = self.get(rn, sp_ok=True)
                self.set(rd, struct.unpack("<Q", self.read(addr, 8))[0])
                self.set(rt2, struct.unpack("<Q", self.read(addr + 8, 8))[0])
                self.set(rn, addr + imm, sp_ok=True)
                name = f"ldp x{rd}, x{rt2}, [x{rn}], #{imm}"
        elif word & 0xFFE00000 == 0xF9000000:
            addr = self.get(rn, sp_ok=True) + (((word >> 10) & 0xFFF) << 3)
            self.write(addr, struct.pack("<Q", self.get(rd)))
            name = f"str x{rd}, [x{rn}]"
        elif word & 0xFFE00000 == 0xF9400000:
            addr = self.get(rn, sp_ok=True) + (((word >> 10) & 0xFFF) << 3)
            self.set(rd, struct.unpack("<Q", self.read(addr, 8))[0])
            name = f"ldr x{rd}, [x{rn}]"
        elif word & 0xFFE0FC00 in (0xF8607800, 0xF8207800, 0x38607800):
            addr = self.get(rn, sp_ok=True) + (self.get(rm) << (3 if word & 0xFF000000 else 0))
            if word & 0xFFE0FC00 == 0xF8607800:
                self.set(rd, struct.unpack("<Q", self.read(addr, 8))[0])
                name = f"ldr x{rd}, [x{rn}, x{rm}, lsl 3]"
            elif word & 0xFFE0FC00 == 0xF8207800:
                self.write(addr, struct.pack("<Q", self.get(rd)))
                name = f"str x{rd}, [x{rn}, x{rm}, lsl 3]"
            else:
                self.set(rd, self.read(addr, 1)[0])
                name = f"ldrb w{rd}, [x{rn}, x{rm}]"
        elif word & 0xFFE00000 == 0x39000000:
            addr = self.get(rn, sp_ok=True) + ((word >> 10) & 0xFFF)
            self.write(addr, bytes([self.get(rd) & 0xFF]))
            name = f"strb w{rd}, [x{rn}]"
        elif word & 0xFFE00C00 == 0x9A800400:
            # csinc rd, xzr, xzr, cond  (cset rd, invert(cond))
            cond = (word >> 12) & 15
            self.set(rd, 0 if self.cond(cond) else 1)
            name = f"cset x{rd}, cond{cond ^ 1}"
        elif word & 0xFFE0FC00 in (0x9AC02000, 0x9AC02800):
            count = self.get(rm) & 63
            if word & 0xFFE0FC00 == 0x9AC02000:
                self.set(rd, self.get(rn) << count)
                name = f"lslv x{rd}, x{rn}, x{rm}"
            else:
                self.set(rd, sx(self.get(rn), 64) >> count)
                name = f"asrv x{rd}, x{rn}, x{rm}"
        elif word & 0xFFE0FC00 == 0x9AC00C00:
            a, b = sx(self.get(rn), 64), sx(self.get(rm), 64)
            self.set(rd, 0 if b == 0 else int(a / b) if (a % b == 0 or (a < 0) == (b < 0)) else -(abs(a) // abs(b)))
            name = f"sdiv x{rd}, x{rn}, x{rm}"
        elif word & 0xFFE0FC00 == 0x9AC00800:
            a, b = self.get(rn), self.get(rm)
            self.set(rd, 0 if b == 0 else a // b)
            name = f"udiv x{rd}, x{rn}, x{rm}"
        elif word & 0xFFE00000 == 0x9B000000:
            ra = (word >> 10) & 31
            product = (self.get(rn) * self.get(rm)) & MASK64
            if word & 0x8000:
                self.set(rd, self.get(ra) - product)
                name = f"msub x{rd}, x{rn}, x{rm}, x{ra}"
            else:
                self.set(rd, self.get(ra) + product)
                name = f"madd x{rd}, x{rn}, x{rm}, x{ra}"
        elif word & 0xFFC00000 in (0x93400000, 0xD3400000):
            # sbfm/ubfm x, x, #0, #imms: sxtb/sxth/sxtw/uxtb/uxth/uxtw
            immr, imms = (word >> 16) & 63, (word >> 10) & 63
            if immr != 0:
                raise ValueError(f"undecoded sbfm/ubfm {word:#010x} at {pc:#x}")
            bits = imms + 1
            value = self.get(rn) & ((1 << bits) - 1)
            if word & 0xFFC00000 == 0x93400000:
                value = sx(value, bits) & MASK64
            self.set(rd, value)
            name = f"{'s' if word & 0xFFC00000 == 0x93400000 else 'u'}xt{bits} x{rd}, w{rn}"
        elif word & 0xFF200000 in (0x8B000000, 0xCB000000, 0xEB000000,
                                    0xAA000000, 0x8A000000, 0xCA000000,
                                    0xAA200000):
            a, b = self.get(rn), self.get(rm)
            op = word & 0xFF200000
            if op == 0x8B000000:
                self.set(rd, a + b); name = f"add x{rd}, x{rn}, x{rm}"
            elif op == 0xCB000000:
                self.set(rd, a - b); name = f"sub x{rd}, x{rn}, x{rm}"
            elif op == 0xEB000000:
                self.set_flags_sub(a, b)
                if rd != 31:
                    self.set(rd, a - b)
                name = f"subs x{rd}, x{rn}, x{rm}"
            elif op == 0xAA000000:
                self.set(rd, a | b); name = f"orr x{rd}, x{rn}, x{rm}"
            elif op == 0xCA000000:
                self.set(rd, a ^ b); name = f"eor x{rd}, x{rn}, x{rm}"
            elif op == 0xAA200000:
                self.set(rd, a | (~b & MASK64)); name = f"orn x{rd}, x{rn}, x{rm}"
            else:
                self.set(rd, a & b); name = f"and x{rd}, x{rn}, x{rm}"
        else:
            raise ValueError(f"undecoded instruction {word:#010x} at {pc:#x}")
        self.trace.append(f"{pc:#x}: {word:08x}  {name}")

    def run(self, limit=1000000):
        for _ in range(limit):
            if self.exit_code is not None:
                return self.exit_code
            self.step()
        raise ValueError("instruction limit exceeded")


def main(argv):
    disasm = "--disasm" in argv
    paths = [a for a in argv[1:] if not a.startswith("--")]
    if len(paths) != 1:
        print(__doc__)
        return 2
    emu = Emu(open(paths[0], "rb").read())
    code = emu.run()
    if disasm:
        print("\n".join(emu.trace), file=sys.stderr)
    sys.stdout.buffer.write(emu.out)
    return code


if __name__ == "__main__":
    sys.exit(main(sys.argv))
