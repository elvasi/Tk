# Tk Compiler Independence Audit

Started 22 December 2026, following elvasi's roadmap. Completion rule:
no claiming independence until the real build process proves it.

## Priority 1 — Real compiler baseline

| Path | Compiler used | Depends on C/cc? |
|---|---|---|
| `make` | `cc src/tk.c` → `build/tk` | Yes, C11 bootstrap |
| `make test` | C bootstrap interpreter/checker | Yes |
| `make test-native` | C bootstrap builds `.tke` via generated C + host `cc` | Yes |
| `make bootstrap` | C bootstrap builds driver0, then Tk driver compiles itself twice | First step only |
| `tools/build_no_c.sh` | Shipped Tk binary in `release/` compiles `compiler/driver.tk`; binary is not in git until a Release is published, script says so clearly | No |
| Tk driver `build` | Tk scanner/parser/type checker/native codegen → ELF/PE/Mach-O bytes | No |
| Tk driver `run/check/tokens/ast/keywords/repl/pkg` | Tk-written | No |
| `tk suite` / `make suite` | Tk driver: check-ok, check-reject, native build+run via `sys_run` fork/exec/wait | No |
| `tools/fuzz.tk` / `make fuzz-tk` | Tk generator + interpreter vs native exit code, 60 programs | No |
| `tools/count_tokens.tk` / `make count-tokens` | Tk regex token counter, totals match Python counter exactly | No (BPE still tiktoken) |

Active Tk-written stages: file scanner, parser/AST, type checker
(stage 6), native codegen, ELF/PE/Mach-O/ARM64 writers, interpreter
(stage 3), driver.

Version records reconciled at v0.9.165 in README, STATUS,
SELF_HOSTING_PROGRESS, AI_GUIDE, PROGRESS, HISTORY, driver, tk.pkg.

## Priority 2 — Self-hosting proof

- Linux: stage1 and stage2 byte-identical, verified repeatedly,
  most recently 22 December 2026 after native f64 stage 1.
- No-C build: `tools/build_no_c.sh` verified, byte-identical result.
- Windows: clean build laptop-verified by elvasi on 2026-12-24.
  In `C:\Users\X\Desktop\Tk-main`, fresh `tk.exe --version`
  printed `Tk driver 0.9.165 (written in Tk)`, tokens/ast passed,
  `tk.exe build hello.tk hello.exe` printed
  `Tk driver: wrote hello.exe`, and `hello.exe` printed
  `Hello, Tk!`. The earlier access-violation crash was root-caused
  in commit `7516010`: `fs.read` loaded the ReadFile byte count as
  a qword while ReadFile writes only a DWORD, so stale stack bits
  became a huge length; `fs.read`, `fs.read_bytes` and `input`
  now use a dword load. This proves the Tk driver building a
  Windows program on Windows; it does not by itself prove the
  full compiler self-build on Windows, and Windows Winsock is
  still unrun.
- Final build without C compiler: proven on Linux given a shipped
  Tk binary; publishing release binaries is the remaining step.

## What still prevents full independence

1. No published GitHub Release with ready Tk binaries, so a new user
   still needs the C bootstrap for the first build. The pack is
   prepared by `tools/release.sh`; publishing is manual
   (docs/RELEASING.md).
2. `make test` / `make test-native` still run through the C bootstrap
   and generated C. `tk suite` (64 checks) now covers check-ok,
   all 24 invalid test files rejected by `tk check`, and native
   build+run in Tk only, but full Makefile parity is not there
   yet: compiler self-tests are not in suite.
3. Windows Winsock stage 1 is compile/import-verified only and
   still unrun on the Windows laptop; the clean build itself was
   laptop-verified on 2026-12-24 (commit `7516010`).
4. macOS Mach-O never run on a Mac.
5. Tk interpreter is a subset; C reference semantics still cover more.

## Roadmap order (elvasi, 22 December 2026)

1. Compiler baseline audit (this document)
2. Prove self-hosting, including Windows 11
3. Correctness: overflow/division edges, missing returns, arrays,
   structs, enums, match, opt/res/try, interpreter-vs-native
   differential tests, regression test per failure
4. Performance/portability benchmarks and optimisation after baselines
5. 1.0.0 release gates: freeze vocabulary/operators/ABI/memory rules,
   consolidate tests, honest docs, every gate must pass

Review progress every five versions; do not ask elvasi to test every
small checkpoint.

## Measured independence, 22 December 2026 evening

Counted lines, excluding build/, docs/archive/ and release binaries:

| Language | Files | Lines | Role |
|---|---:|---:|---|
| Tk | 165 | 15,782 | compiler, driver, tests, examples, stdlib, tools |
| C | 3 | 653 | first-build bootstrap (646+) + 2 benchmark programs |
| Python | 14 | 502 | ARM emulator, fuzz/count originals, bench programs |
| Shell | 10 | 485 | bootstrap/release/test scripts |
| JavaScript | 2 | 437 | TkForge editor only |
| PowerShell | 2 | 29 | Windows launch helpers |
| Go / Rust | 9 + 9 | 170 + 136 | token-bench comparison programs only |

Tk is 96.1% of Tk+C lines and 86.7% of all counted code lines.
Compiler alone: 9,543 Tk lines in 29 files.

Moved to Tk in this pass: `sys_run` builtin (fork/exec/wait,
Linux), `tk suite` harness (74 pass, all 24 invalid files rejected), `tools/fuzz.tk` (70 pass),
`tools/count_tokens.tk` (totals 503/547/790/770, exact match with
the Python regex counter). Also fixed a scanner segfault:
unterminated block comment now reports a parse error, exit 1.

Still other languages, honestly: C bootstrap for the very first
build until release binaries are published; Python ARM64 emulator
(no native bitwise operators in Tk yet, so a port would be
arithmetic-only and slow) and tiktoken BPE counts; shell bootstrap
script; JavaScript inside VS Code (editor host requirement).
