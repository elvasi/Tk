# Tk v0.9.143 — Integer bugs

- Integer literals above 2^31 were truncated to 32 bits in native
  codegen (`1000000000000` printed -727379968). `ng_mov_imm` now
  emits movabs imm64 outside the imm32 range.
- Add/subtract/multiply overflow traps in native code
  (`Tk runtime error: integer overflow`, exit 1), matching the
  interpreter.
- Printing INT_MIN works (unsigned magnitude division in the
  print routine; was garbage characters).
- Bootstrap byte-identical, suites pass.
