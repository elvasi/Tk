# ARM64 target — stage 3

`tk build hello.tk hello.arm` writes a real ARM64 (AArch64) Linux ELF
executable, hand-encoded in Tk (`compiler/arm64_writer.tk`): no
assembler, no linker, no C.

Stage 3 subset: script mode or `fn main`, plus integer functions
with up to 8 parameters, calls, mutual recursion and self-recursion
(locals live in stack frames, so recursion cannot clobber caller
variables); integer/boolean variables, expressions (`+ - * / %`,
comparisons, `&& || !`, parentheses, `len` of a string), assignment
and compound assignment, `if`/`els`/`elif`, `whl`/`while`, `for`
ranges with `step`, `brk`/`cnt`, `out(integer)`, `out("literal")`,
`out(string name)` in main, `ret` value/exit code. Division/modulo
by zero prints the same runtime error as native and exits 1.
Overflow is not trapped on ARM64 yet.

Anything else (modules, structs, enums, match, arrays, floats,
string parameters/locals, wrong argument count) is rejected with a
compile failure instead of being silently dropped.

Android PIE stage: `tk build hello.tk hello.apie` writes a
position-independent `ET_DYN` ARM64 ELF (load base 0, PT_LOAD +
PT_DYNAMIC, no relocations needed because all emitted code is
PC-relative). See [ANDROID.md](ANDROID.md) for what is still
missing before this is an Android app.

Verification: `file` reports ELF 64-bit ARM aarch64, e_machine 183;
`tools/arm64_tests.sh` differential-tests native output against
`tools/arm64_emulate.py`, a small emulator for exactly the emitted
instruction subset (hello, loops/if, expressions, comparisons,
nested break/continue, step, string variables, division by zero,
fn main, function calls, fib recursion, function locals, mutual
recursion, Android PIE, plus rejection cases).

Honest limit: not run on ARM hardware or qemu (neither available on
the development machine). The emulator is a semantics check, not a
substitute for a real run. Consoles also need official dev kits and
platform approval.
