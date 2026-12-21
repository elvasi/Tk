# Tk v0.9.110 — scanner keyword and type classification

- `compiler/file_scanner.tk` now classifies words instead of reporting every word as an identifier:
  - kind 6: keywords — the 100-word registry plus compact/canonical forms `els`, `whl`, `ret`, `brk`, `cnt`, `stc`, `enm`, `mtc`, `typ`, `step`, and `as` (111 words).
  - kind 7: type names — `str`, `bol`, integer/float widths, `chr`, `byt`, `v0d`, `opt`, `res`, `array`, and legacy long forms (25 words).
  - kind 1 remains for ordinary identifiers and API names such as `out`, `len`, `push`, and `fs`.
- Classification is done in Tk by matching the scanned word against pipe-delimited keyword/type tables, with exact length checks so prefixes such as `letter` or `fnord` stay identifiers.
- The scanner self-test now asserts sample keyword/type counts and a compact-spelling set, then scans its own source and `examples/hello.tk` with zero error tokens in both interpreter and native runs.
- Still missing before parser integration: line/column diagnostics, keyword IDs beyond kind classification, module loading, and capacity-aware array growth.
