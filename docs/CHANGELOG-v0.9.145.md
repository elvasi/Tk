# Tk v0.9.145 — Driver parity, C bootstrap shrinking role

The Tk-written driver now covers the C bootstrap commands:
- `build` (ELF + Windows PE), `check`, `--version` (existing)
- `run input.tk [args...]` — compiles natively and execs
  (new `exec_from` builtin, execve)
- `tokens input.tk`, `ast input.tk`
- Build outputs are made executable (`fs.make_executable`)
- `tools/release.sh` builds `release/tk` from an existing Tk
  driver; C is only the first-build fallback.

Still C-only: `keywords`/`keyword` listing and the reference
interpreter semantics. Deleting src/tk.c needs those in Tk plus a
published release binary.
- Bootstrap byte-identical, suites 110/120.
