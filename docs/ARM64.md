# ARM64 target — stage 5

`tk build hello.tk hello.arm` writes a real ARM64 (AArch64) Linux ELF
executable, hand-encoded in Tk (`compiler/arm64_writer.tk`): no
assembler, no linker, no C.

Stage 5 subset: script mode or `fn main`, plus integer functions
with up to 8 parameters, calls, mutual recursion and self-recursion
(locals live in stack frames, so recursion cannot clobber caller
variables); integer/boolean variables, expressions (`+ - * / %`,
comparisons, `&& || !`, parentheses, `len`), assignment and
compound assignment (including `xs[i] += expr`), `if`/`els`/`elif`,
`whl`/`while`, `for` ranges with `step`, `brk`/`cnt`,
`out(integer)`, `out("literal")`, `out(string name)` in main,
`ret` value/exit code. Division/modulo by zero prints the same
runtime error as native and exits 1. Narrow integer stores
(`i8`/`i16`/`i32`/`u8`/`u16`/`u32` declaration, assignment,
parameters, returns and `i32` struct fields) trap on range overflow
with the same message; general `i64` arithmetic overflow is not
trapped on ARM64 yet.

Stage 4 adds, in main only: static integer arrays (literal,
index load/store, `len`, `for x in xs`, bounds trap with the native
error message) and known strings (index byte, `len`, `==`/`!=`,
concatenation of literals and names). Array data is 8-byte aligned
after the string blob. Dynamic `push`, string/array parameters and
locals, and runtime-built strings are not supported yet.

Stage 5 adds integer structs and enums/match, lowered before
codegen (`a64_se_expand`): a struct variable becomes one plain
variable per field, an enum variable becomes a tag plus an integer
payload, and `mtc` becomes an if/els chain on the tag. It works in
script mode, `fn main` and inside integer functions (struct locals
included). Limits: integer/boolean fields and payloads only,
struct/enum variable names unique program-wide, at most 10 variants,
no struct/enum parameters, returns, whole-value use or nested
match. `examples/arm64_structs.tk` and the existing
`examples/structs_enums_match.tk` both build and emulate.

Modules load through `a64_load_module` (recursive, library
self-test main stripped), so a script body plus `use` imports
works when the imported code is inside the subset. Anything else
(floats, wrong argument count, unsupported
struct/enum shapes) is rejected with a compile failure instead of
being silently dropped.

Android PIE stage 3: `tk build hello.tk hello.apie` writes a
position-independent `ET_DYN` ARM64 ELF (load base 0, PT_LOAD +
PT_INTERP naming `/system/bin/linker64` + PT_DYNAMIC with
DT_NEEDED `libc.so`, no relocations needed because all emitted
code is PC-relative; still no libc PLT calls, raw syscalls only).
`file` reports it dynamically linked with that interpreter. See
[ANDROID.md](ANDROID.md) for what is still missing before this is
an Android app.

ARM64 Mach-O stage 2 shape: `tk build hello.tk hello.amach`
writes a Mach-O 64 ARM64 executable (MH_MAGIC_64, CPU_TYPE_ARM64,
one __TEXT segment, LC_LOAD_DYLINKER `/usr/lib/dyld`,
LC_LOAD_DYLIB `/usr/lib/libSystem.B.dylib`, LC_MAIN) using macOS
ARM64 syscalls (`x16` number, `svc #0x80`: write 4, exit 1) and
calling no libSystem functions yet. `file` reports "Mach-O 64-bit
arm64 executable". Honest limit: no code signature, so modern
macOS/iOS will still refuse to run it unsigned; iOS also needs an
app bundle and signing.
Verified by header parse and the instruction emulator, not on
Apple hardware. Consoles: see [CONSOLES.md](CONSOLES.md).

Verification: `file` reports ELF 64-bit ARM aarch64, e_machine 183;
`tools/arm64_tests.sh` differential-tests native output against
`tools/arm64_emulate.py`, a small emulator for exactly the emitted
instruction subset (hello, loops/if, expressions, comparisons,
nested break/continue, step, string variables, division by zero,
fn main, function calls, fib recursion, function locals, mutual
recursion, Android PIE, ARM64 Mach-O, arrays, for-in, string
stage 4 arrays/strings, bounds traps, structs, enums/match, narrow
integer overflow trap, plus rejection cases; 37 checks).
`tools/fuzz_differential.py` generates 60 deterministic script
programs and checks native, interpreter, ARM64 ELF and ARM64
Mach-O outputs agree.

Honest limit: not run on ARM hardware or qemu (neither available on
the development machine). The emulator is a semantics check, not a
substitute for a real run. Consoles also need official dev kits and
platform approval.
