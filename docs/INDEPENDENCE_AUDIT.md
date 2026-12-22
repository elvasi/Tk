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
| `tools/build_no_c.sh` | Shipped Tk binary compiles `compiler/driver.tk` | No |
| Tk driver `build` | Tk scanner/parser/type checker/native codegen → ELF/PE/Mach-O bytes | No |
| Tk driver `run/check/tokens/ast/keywords/repl/pkg` | Tk-written | No |

Active Tk-written stages: file scanner, parser/AST, type checker
(stage 4), native codegen, ELF/PE/Mach-O writers, interpreter
(stage 2, subset), driver.

Version records reconciled at v0.9.163 in README, STATUS,
SELF_HOSTING_PROGRESS, AI_GUIDE, PROGRESS, HISTORY, driver, tk.pkg.

## Priority 2 — Self-hosting proof

- Linux: stage1 and stage2 byte-identical, verified repeatedly,
  most recently 22 December 2026 after native f64 stage 1.
- No-C build: `tools/build_no_c.sh` verified, byte-identical result.
- Windows 11: Tk programs and driver commands verified on elvasi's
  laptop; clean `tk.exe build test.tk test.exe` fix (16 KiB frame,
  page-by-page probing) awaiting laptop verification. **Not yet proven.**
- Final build without C compiler: proven on Linux given a shipped
  Tk binary; publishing release binaries is the remaining step.

## What still prevents full independence

1. No published GitHub Release with ready Tk binaries, so a new user
   still needs the C bootstrap for the first build.
2. `make test` / `make test-native` still run through the C bootstrap
   and generated C; test harness has not moved to the Tk driver.
3. Windows clean-build verification pending on real hardware.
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
