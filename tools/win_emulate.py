#!/usr/bin/env python3
"""Run a Tk-built Windows PE under Unicorn with stubbed WinAPI imports.

This is how Windows-only crashes are reproduced without a Windows
machine: the clean-build crash (ReadFile DWORD byte count loaded as
a qword) and the `tk.exe run hello.tk` crash (Linux exec routine
dereferencing the saved Linux stack pointer, null on Windows).
The emulator shows the faulting instruction and registers.

CreateProcessA is stubbed by recursively emulating the child PE
from the virtual file system, sharing files and stdout, so
`tk.exe run hello.tk` (driver spawns the temp .exe) can be tested
end to end. WaitForSingleObject/GetExitCodeProcess report the
child exit code.

Usage:
    python3 tools/win_emulate.py program.exe "tk.exe run hello.tk" [seedfile ...]

Seed files are placed in a virtual file system under their base
name. Files the program writes are dumped to ./winemu-out/.
Exit status is the program's exit code, or 139 on a fault.
Requires the `unicorn` package (capstone optional, for disassembly).
"""
import os
import struct
import sys

try:
    from unicorn import Uc, UcError, UC_ARCH_X86, UC_MODE_64, UC_HOOK_CODE, UC_HOOK_MEM_INVALID
    from unicorn.x86_const import (
        UC_X86_REG_RAX, UC_X86_REG_RBX, UC_X86_REG_RCX, UC_X86_REG_RDX,
        UC_X86_REG_RSI, UC_X86_REG_RDI, UC_X86_REG_RBP, UC_X86_REG_RSP,
        UC_X86_REG_RIP, UC_X86_REG_R8, UC_X86_REG_R9,
    )
except ImportError:
    sys.exit("win_emulate: needs the unicorn package (pip install unicorn)")


def parse_first_token(cmdline):
    cmdline = cmdline.strip()
    if cmdline.startswith('"'):
        end = cmdline.find('"', 1)
        return cmdline[1:end] if end > 0 else cmdline[1:]
    return cmdline.split()[0] if cmdline.split() else ""


def run_pe(data, cmdline, files, stdout, depth=0):
    """Emulate one PE image. Returns exit code, or None on fault."""
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe_off:pe_off + 4] != b"PE\0\0":
        print("win_emulate: not a PE file")
        return None
    nsec = struct.unpack_from("<H", data, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe_off + 20)[0]
    opt = pe_off + 24
    entry_rva, = struct.unpack_from("<I", data, opt + 16)
    image_base, = struct.unpack_from("<Q", data, opt + 24)
    size_image, = struct.unpack_from("<I", data, opt + 56)

    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    img = image_base
    uc.mem_map(img, (size_image + 0xFFF) & ~0xFFF)
    uc.mem_write(img, data[:512])
    sec_off = opt + opt_size
    for i in range(nsec):
        s = sec_off + i * 40
        _vsize, vaddr, rawsize, rawptr = struct.unpack_from("<IIII", data, s + 8)
        uc.mem_write(img + vaddr, data[rawptr:rawptr + rawsize])

    # Replace every import with a stub address we intercept.
    stub_base = 0x7FF000000000
    uc.mem_map(stub_base, 0x10000)
    uc.mem_write(stub_base, b"\xC3" * 0x10000)
    stub_names = {}
    imp_rva, _imp_size = struct.unpack_from("<II", data, opt + 112 + 8)
    desc = img + imp_rva
    while True:
        ilt_rva, _, _, _name_rva, iat_rva = struct.unpack_from("<IIIII", uc.mem_read(desc, 20))
        if ilt_rva == 0 and iat_rva == 0:
            break
        j = 0
        while True:
            ent, = struct.unpack_from("<Q", uc.mem_read(img + ilt_rva + j * 8, 8))
            if ent == 0:
                break
            # Clamp: the last hint/name entry can sit near the end
            # of the mapped image, and a flat 64-byte read faults.
            name_len = max(1, min(64, img + size_image - (img + ent + 2)))
            fname = bytes(uc.mem_read(img + ent + 2, name_len)).split(b"\0")[0].decode()
            stub = stub_base + len(stub_names) * 16
            stub_names[stub] = fname
            uc.mem_write(img + iat_rva + j * 8, struct.pack("<Q", stub))
            j += 1
        desc += 20

    stack_base, stack_size = 0x100000000, 64 * 1024 * 1024
    uc.mem_map(stack_base, stack_size)
    heap_base, heap_size = 0x200000000, 512 * 1024 * 1024
    uc.mem_map(heap_base, heap_size)
    heap_ptr = [heap_base]
    misc = 0x300000000
    uc.mem_map(misc, 0x100000)
    uc.mem_write(misc, cmdline.encode() + b"\0")

    handles = {}
    proc_handles = {}
    next_handle = [100]
    exit_code = [None]
    fault = [False]

    def read_str(addr):
        for size in (4096, 1024, 256, 64):
            try:
                return bytes(uc.mem_read(addr, size)).split(b"\0")[0].decode(errors="replace")
            except UcError:
                continue
        return ""

    def handle_api(name):
        rcx = uc.reg_read(UC_X86_REG_RCX)
        rdx = uc.reg_read(UC_X86_REG_RDX)
        r8 = uc.reg_read(UC_X86_REG_R8)
        r9 = uc.reg_read(UC_X86_REG_R9)
        rsp = uc.reg_read(UC_X86_REG_RSP)

        def stack_arg(n):  # 5th argument is n=0, past return addr + shadow space
            return struct.unpack("<Q", uc.mem_read(rsp + 0x28 + n * 8, 8))[0]

        ret = 0
        if name == "GetStdHandle":
            ret = {0xFFFFFFF6: 10, 0xFFFFFFF5: 11, 0xFFFFFFF4: 12}.get(rcx & 0xFFFFFFFF, 11)
        elif name == "WriteFile":
            chunk = bytes(uc.mem_read(rdx, r8))
            if rcx in (1, 2, 11, 12):
                stdout.extend(chunk)
            elif rcx in handles:
                f = handles[rcx]
                content = files[f["name"]]
                end = f["pos"] + r8
                if end > len(content):
                    content.extend(b"\0" * (end - len(content)))
                content[f["pos"]:end] = chunk
                f["pos"] = end
            if r9:
                uc.mem_write(r9, struct.pack("<I", r8))
            ret = 1
        elif name == "ExitProcess":
            exit_code[0] = rcx & 0xFFFFFFFF
            uc.emu_stop()
            return
        elif name == "VirtualAlloc":
            size = max((rdx + 0xFFF) & ~0xFFF, 0x1000)
            ret = heap_ptr[0]
            heap_ptr[0] += size
            if heap_ptr[0] > heap_base + heap_size:
                print("win_emulate: heap exhausted")
                fault[0] = True
                uc.emu_stop()
                return
        elif name == "GetCommandLineA":
            ret = misc
        elif name == "GetEnvironmentVariableA":
            ret = 0
        elif name == "CreateFileA":
            fname = read_str(rcx)
            disp = stack_arg(0) & 0xFFFFFFFF
            if disp == 2:  # CREATE_ALWAYS
                files[fname] = bytearray()
            elif fname not in files:
                uc.reg_write(UC_X86_REG_RAX, 0xFFFFFFFFFFFFFFFF)
                return
            h = next_handle[0]
            next_handle[0] += 1
            handles[h] = {"name": fname, "pos": 0}
            ret = h
        elif name == "ReadFile":
            f = handles.get(rcx)
            if f is None:
                ret = 0
            else:
                chunk = bytes(files[f["name"]][f["pos"]:f["pos"] + r8])
                uc.mem_write(rdx, chunk)
                f["pos"] += len(chunk)
                if r9:
                    # DWORD only, exactly like real Windows: this is
                    # what exposed the qword-load crash.
                    uc.mem_write(r9, struct.pack("<I", len(chunk)))
                ret = 1
        elif name == "CloseHandle":
            handles.pop(rcx, None)
            proc_handles.pop(rcx, None)
            ret = 1
        elif name == "GetFileSize":
            f = handles.get(rcx)
            ret = len(files[f["name"]]) if f else 0xFFFFFFFF
            if rdx:
                uc.mem_write(rdx, struct.pack("<I", 0))
        elif name == "CreateProcessA":
            child_cmdline = read_str(rdx) if rdx else read_str(rcx)
            exe = parse_first_token(child_cmdline)
            child_data = files.get(exe)
            if child_data is None:
                for key, content in files.items():
                    if os.path.basename(key.replace("\\", "/")) == os.path.basename(exe.replace("\\", "/")):
                        child_data = content
                        break
            if child_data is None or depth >= 4:
                print(f"win_emulate: CreateProcessA cannot find {exe!r} (depth {depth})")
                ret = 0
            else:
                child_exit = run_pe(bytes(child_data), child_cmdline, files, stdout, depth + 1)
                if child_exit is None:
                    child_exit = 139
                pi = stack_arg(5)
                hproc = next_handle[0]
                hthread = next_handle[0] + 1
                next_handle[0] += 2
                proc_handles[hproc] = child_exit
                proc_handles[hthread] = child_exit
                uc.mem_write(pi, struct.pack("<QQII", hproc, hthread, 4242, 4243))
                ret = 1
        elif name == "WaitForSingleObject":
            ret = 0  # WAIT_OBJECT_0; child already ran to completion
        elif name == "GetExitCodeProcess":
            if rdx:
                uc.mem_write(rdx, struct.pack("<I", proc_handles.get(rcx, 127) & 0xFFFFFFFF))
            ret = 1
        else:
            print(f"win_emulate: unstubbed {name}, returning failure")
            ret = 0xFFFFFFFFFFFFFFFF if name in ("socket", "accept") else 1
        uc.reg_write(UC_X86_REG_RAX, ret & 0xFFFFFFFFFFFFFFFF)

    last = []

    def hook_code(uc_, address, size, user):
        if stub_base <= address < stub_base + 0x10000:
            handle_api(stub_names.get(address, "ExitProcess"))
            if exit_code[0] is not None or fault[0]:
                return
            rsp = uc.reg_read(UC_X86_REG_RSP)
            retaddr, = struct.unpack("<Q", uc.mem_read(rsp, 8))
            uc.reg_write(UC_X86_REG_RSP, rsp + 8)
            uc.reg_write(UC_X86_REG_RIP, retaddr)
            return
        last.append(address)
        if len(last) > 40:
            last.pop(0)

    def hook_mem_invalid(uc_, access, address, size, value, user):
        rip = uc.reg_read(UC_X86_REG_RIP)
        print(f"\nwin_emulate: invalid memory access addr={address:#x} size={size} "
              f"rip={rip:#x} (rva {rip - img:#x})")
        for rname, reg in [("rax", UC_X86_REG_RAX), ("rbx", UC_X86_REG_RBX),
                           ("rcx", UC_X86_REG_RCX), ("rdx", UC_X86_REG_RDX),
                           ("rsi", UC_X86_REG_RSI), ("rdi", UC_X86_REG_RDI),
                           ("rbp", UC_X86_REG_RBP), ("rsp", UC_X86_REG_RSP),
                           ("r8", UC_X86_REG_R8), ("r9", UC_X86_REG_R9)]:
            print(f"  {rname}={uc.reg_read(reg):#018x}")
        print("  last rips (rva):", [hex(a - img) for a in last])
        try:
            from capstone import Cs, CS_ARCH_X86, CS_MODE_64
            md = Cs(CS_ARCH_X86, CS_MODE_64)
            for ins in md.disasm(bytes(uc.mem_read(rip - 32, 96)), rip - 32):
                mark = ">>>" if ins.address == rip else "   "
                print(f"{mark} {ins.address - img:#x}: {ins.mnemonic} {ins.op_str}")
        except Exception:
            pass
        fault[0] = True
        return False

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.hook_add(UC_HOOK_MEM_INVALID, hook_mem_invalid)

    rsp = stack_base + stack_size - 0x1000 - 8  # rsp % 16 == 8, like Windows entry
    uc.reg_write(UC_X86_REG_RSP, rsp)
    uc.mem_write(rsp, struct.pack("<Q", stub_base + 0x8000))
    try:
        uc.emu_start(img + entry_rva, 0, count=2000_000_000)
    except UcError as e:
        print("win_emulate:", e, "rip rva", hex(uc.reg_read(UC_X86_REG_RIP) - img))
        fault[0] = True

    if fault[0]:
        return None
    return exit_code[0] if exit_code[0] is not None else 0


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    exe_path, cmdline, seeds = sys.argv[1], sys.argv[2], sys.argv[3:]
    data = open(exe_path, "rb").read()
    files = {}
    for seed in seeds:
        files[os.path.basename(seed)] = bytearray(open(seed, "rb").read())
    stdout = bytearray()
    code = run_pe(data, cmdline, files, stdout)
    sys.stdout.write(bytes(stdout).decode(errors="replace"))
    written = {k: v for k, v in files.items()
               if os.path.basename(k) not in [os.path.basename(s) for s in seeds]}
    if written:
        os.makedirs("winemu-out", exist_ok=True)
        for name, content in written.items():
            with open(os.path.join("winemu-out", os.path.basename(name)), "wb") as fh:
                fh.write(bytes(content))
            print(f"win_emulate: wrote winemu-out/{os.path.basename(name)} ({len(content)} bytes)")
    if code is None:
        sys.exit(139)
    sys.exit(code)


if __name__ == "__main__":
    main()
