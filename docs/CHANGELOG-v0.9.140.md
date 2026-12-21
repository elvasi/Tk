# Tk v0.9.140 — Compiler speed

- `ng_is` compares tokens in place (`scan_token_is`) instead of
  allocating a string slice for every check.
- Type checker import walk tracks seen files; transitive imports were
  re-parsed exponentially.
- Measured: stage1 compiling the driver 72s -> 35s; `check` on the
  driver 27s -> 14s; `make bootstrap` 75s -> 44s. Output unchanged
  (stage1 == stage2 byte-identical).
- Tried and reverted: ng_text cache (made it slower).
