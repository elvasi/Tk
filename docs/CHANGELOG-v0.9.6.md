# Tk v0.9.6

- Added TKS v1, a Tk-native executable project-status file at `project/status.tks`.
- Added a Tk-written status vocabulary/validation registry in
  `compiler/status_format.tk`.
- Added tests for all seven status states and unknown-state rejection.
- Added a machine-readable status report executable through the current Tk
  bootstrap.
- No C implementation was added or changed.

## Limitations

TKS v1 is currently executable Tk source, not yet a standalone declarative data
format. The bootstrap still parses it using the legacy parser. Tk still lacks
arbitrary file reading, character indexing, a Tk-written lexer/parser, and
self-hosted code generation. The legacy C bootstrap and GCC native backend
remain dependencies.

## Windows verification

Run `make`, `make test`, and `make test-native` from MSYS2 UCRT64. The new
TKS checks are `compiler/status_format.tk`, `tests/status_format.tk`, and
`project/status.tks`. They should print `PASS` and report `TKS/1`. Windows
verification remains pending until these commands are run on a Windows machine.
