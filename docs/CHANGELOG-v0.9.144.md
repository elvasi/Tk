# Tk v0.9.144 — Windows fs/argv/env/input

- PE imports expanded to 10 kernel32 functions: GetCommandLineA,
  GetEnvironmentVariableA, CreateFileA, ReadFile, CloseHandle,
  GetFileSize added.
- Windows runtime routines: argc/argv (command-line parsing with
  quotes), env, input (stdin ReadFile), fs.read/write/exists and
  fs.read_bytes/write_bytes (CreateFileA/ReadFile/WriteFile).
- Verified: PE32+ parses, import table lists all 10 functions.
  Not run on Windows/Wine (none available here) — first real test
  is running a generated .exe on Windows.
- Bootstrap byte-identical, suites 110/120.
