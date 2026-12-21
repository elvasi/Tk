# Tk v0.9.135 — argc/argv, real driver arguments

- `argc()` and `argv(i)` builtins in all three backends: interpreter,
  C backend, and Tk native codegen (initial stack pointer saved at
  entry; ELF segment is now R+W+X so the slot is writable).
- `compiler/driver.tk` takes real arguments:
  `tk_driver input.tk [output]` — no more path file.
- `make bootstrap` uses arguments and still passes byte-identical
  (98,052 bytes, stage1 == stage2).
- `tk run file.tk args...` passes program arguments.
