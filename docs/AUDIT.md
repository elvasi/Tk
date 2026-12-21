# Tk deep audit — v0.9.153 (2026-12-21)

Scanned: every folder (357 files excl. build/), C warnings,
examples/stdlib/bench run, compiler/*.tk Tk-check, duplicates,
binaries, TODOs, dead code.

## Fixed in this pass
- compiler/codegen.tk: reserved names label/err/target/step/asm
  renamed; Tk parser now accepts it (0 type errors), runs PASS.
- compiler/loop_control.tk: reserved parameter `step` renamed;
  check 0 errors.
- src/tk.c: 2 misleading-indentation warnings fixed.
  Remaining warning: overlength string literal (C99 limit note).

## Findings (not yet fixed)
- Dead/trash candidates: ~2,183 lines of compiler/*_model.tk and
  similar model files used only by their own tests/Makefile lines;
  docs/archive/ (~100 files, local only); bench/ old workloads;
  vocab/*.tkv, project/status.tks, tk-file-io-example.txt.
- Binaries in tree: benchmarks/fib_c, fib_tk, sum_c, sum_tk,
  release/tk (not in .gitignore).
- 16 consolidated changelog files + old design docs still on
  GitHub (deletions paused by owner).
- bench/cpu_function_calls.tk: 10M iterations too slow in
  interpreter (>5s timeout); native only.
- driver.tk/native_codegen.tk check takes >10s (slow checker).
- No TODO/FIXME markers. 15 duplicate-content .tk files
  (model/test pairs).
- Known language gaps: floats in native codegen, maps, leaks,
  generic structs, interpreter arrays/structs/fs, Windows/Mac
  runs unverified, token-count claim unproven.

