# Tk v0.9.98

## Windows development workflow

- Added `tools/windows-ucrt64.sh` with an explicit MSYS2 UCRT64 guard and GCC/Make prerequisite checks.
- Added `make windows-ucrt64` as a single entry point for clean build, interpreter tests, native-build tests, smoke checks, and package assembly.
- Added PowerShell wrappers for bootstrap commands and launching generated `.tke` files by explicit path.
- Added `docs/WINDOWS-UCRT64.md` with package installation, build, test, and run instructions.
- Package output includes the bootstrap executable, Tk source, compiler modules, standard library, examples, tests, project status, and docs.

## Verification boundary

Shell syntax and Linux regression tests can be checked in the current environment. No Windows/MSYS2 runtime is available here, so this release does not claim that the Windows executable or `.tke` launch path has been tested on Windows. The active compiler remains the C11 bootstrap and native builds still emit temporary C and invoke GCC.
