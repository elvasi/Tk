# Tk v0.9.138 — Windows PE writer in Tk

- `compiler/pe_writer.tk`: PE32+ x64 writer written in Tk. One .text
  section (R+W+X), console subsystem, kernel32 import table
  (GetStdHandle, WriteFile, ExitProcess) with ILT/IAT.
- Proof: hand-encoded hello code calling through the IAT writes
  `build/tk_pe_test.exe` (1,024 bytes); `file` reports
  "PE32+ executable (console) x86-64, for MS Windows" and objdump
  reads the import table. Not yet run on Windows.
- Honest limit: native codegen still emits Linux syscalls, so Tk
  programs do not run on Windows yet. Next: Windows runtime routines
  (print/file/exit via WinAPI) in native codegen.
