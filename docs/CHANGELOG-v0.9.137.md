# Tk v0.9.137 — Driver commands, docs reconciled

External review was right on two points: the README said "not
self-hosted" while the changelog reported self-recompilation, and
project/status.tks + release gate were stale. Fixed with the precise
distinction: self-recompiling compile driver — yes (byte-identical,
make bootstrap); fully independent toolchain — not yet.

- Driver commands: `build input [output]`, `check input` (Tk scanner
  + parser + type checker connected), `--version`.
- README/STATUS/release-gate/status.tks reconciled to v0.9.137.
