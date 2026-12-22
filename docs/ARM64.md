# ARM64 target — stage 2

`tk build hello.tk hello.arm` writes a real ARM64 (AArch64) Linux ELF
executable, hand-encoded in Tk (`compiler/arm64_writer.tk`): no
assembler, no linker, no C.

Stage 2 subset: script mode or `fn main`; integer/boolean variables
(up to 10, in x19-x28), integer expressions (`+ - * / %`, comparisons,
`&& || !`, parentheses, `len` of a string), assignment and compound
assignment, `if`/`els`/`elif`, `whl`/`while`, `for` ranges with
`step`, `brk`/`cnt`, `out(integer)`, `out("literal")`,
`out(string name)`, `ret` exit code. Division/modulo by zero prints
the same runtime error as native and exits 1. Overflow is not
trapped on ARM64 yet.

Anything else (other functions, modules, structs, enums, match,
arrays, floats, calls) is rejected with a compile failure instead of
being silently dropped.

Verification: `file` reports ELF 64-bit ARM aarch64, e_machine 183;
`tools/arm64_tests.sh` differential-tests native output against
`tools/arm64_emulate.py`, a small emulator for exactly the emitted
instruction subset (hello, loops/if, expressions, comparisons,
nested break/continue, step, string variables, division by zero,
fn main, plus rejection cases). The Tk interpreter differential is
19/19 examples matching native.

Honest limit: not run on ARM hardware or qemu (neither available on
the development machine). The emulator is a semantics check, not a
substitute for a real run. Android packaging route and blockers:
[ANDROID.md](ANDROID.md). Consoles also need official dev kits and
platform approval.
