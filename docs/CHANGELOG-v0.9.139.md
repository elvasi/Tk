# Tk v0.9.139 — Windows runtime routines

- Native codegen target switch: `native_codegen_win` /
  `native_codegen_file_win`. Driver: output ending `.exe` builds a
  Windows PE, otherwise Linux ELF.
- Windows routines via kernel32 IAT: print int/str (WriteFile +
  GetStdHandle), exit (ExitProcess), alloc (VirtualAlloc).
  IAT call fixups computed from final code size.
- `tk_driver build examples/hello.tk hello.exe` produces a PE32+
  console executable; stage1 (Tk-compiled driver) does the same.
- Not yet: Windows file I/O, argc/argv/env/input on Windows, and no
  Windows/Wine run verification yet. Bootstrap byte-identical,
  suites 110/120.
