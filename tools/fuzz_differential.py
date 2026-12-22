#!/usr/bin/env python3
"""Deterministic fuzz differential for Tk script programs.

Generates small script-mode programs from a fixed seed and compares
four execution paths that should agree: native x86 build, Tk
interpreter, ARM64 ELF via tools/arm64_emulate.py, and ARM64 Mach-O
via the same emulator. This is a semantics check, not a run on ARM
or Apple hardware.

Usage: python3 tools/fuzz_differential.py [tk-driver] [count]
"""
import random
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def gen(rng):
    a, b, c = (rng.randint(1, 30) for _ in range(3))
    op = rng.choice(["+", "-", "*"])
    kind = rng.randrange(6)
    if kind == 0:
        return f"x={a}\ny={b}\nout(x{op}y, x*2+y)\nfor i in 0..{c % 7 + 1}\n x+=i\nout(x)\n"
    if kind == 1:
        return (f"xs=[{a},{b},{c}]\nout(xs[0]+xs[2], len(xs))\n"
                f"xs[1]+={a}\nfor v in xs\n out(v)\n")
    if kind == 2:
        word = rng.choice(["tk", "forge", "arm", "hello"])
        return (f'msg="{word}"\nout(msg+"!", len(msg), msg[0])\n'
                f'out(msg=="{word}", msg!="no")\n')
    if kind == 3:
        return (f"fn f(n)\n if n<2\n  ret n+{a}\n ret f(n-1)+{b % 5}\n"
                f"out(f({c % 9 + 2}))\n")
    if kind == 4:
        return (f"total=0\nfor i in 1..={c % 12 + 1}\n if i%{b % 4 + 2}==0\n"
                f"  total+=i\nout(total)\nwhl total>{a}\n total-={b % 6 + 1}\nout(total)\n")
    return (f"xs=[{a},{b},{c},{a + b}]\ntotal=0\nfor i in 0..len(xs)\n"
            f" total+=xs[i]\nout(total, xs[len(xs)-1])\n")


def run(cmd):
    proc = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
    return proc.returncode, proc.stdout + proc.stderr


def main(argv):
    tk = argv[1] if len(argv) > 1 else "./build/tk_stage1"
    count = int(argv[2]) if len(argv) > 2 else 60
    rng = random.Random(20261222)
    failures = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        for i in range(count):
            src = gen(rng)
            prog = tmp / "prog.tk"
            prog.write_text(src)
            results = {}
            code, _ = run([tk, "build", str(prog), str(tmp / "prog.tke")])
            results["native"] = run([str(tmp / "prog.tke")]) if code == 0 else (code, "build failed")
            results["interp"] = run([tk, "interp", str(prog)])
            for label, suffix in (("arm", "prog.arm"), ("amach", "prog.amach")):
                code, _ = run([tk, "build", str(prog), str(tmp / suffix)])
                if code != 0:
                    results[label] = (code, "build failed")
                else:
                    results[label] = run([sys.executable, str(ROOT / "tools/arm64_emulate.py"),
                                           str(tmp / suffix)])
            values = set(results.values())
            if len(values) != 1:
                failures += 1
                print(f"FAIL case {i}:\n{src}{results}")
    if failures:
        print(f"FUZZ DIFFERENTIAL: FAIL ({failures}/{count})")
        return 1
    print(f"FUZZ DIFFERENTIAL: PASS ({count} programs, native/interp/arm/amach agree)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
