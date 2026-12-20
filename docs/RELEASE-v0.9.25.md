# Tk v0.9.25 release checkpoint

This checkpoint covers v0.9.21 through v0.9.25. It adds seven independently tested Tk-source models and a proposed EBNF grammar. The models define semantics and data contracts for composite types, loop controls, Option/Result, arena allocation, system capabilities, diagnostics and formatting.

## Verification

- `make clean`
- `make`
- `make test`
- `make test-native`

All commands must pass in the build environment before release. Windows verification is pending user testing.

## Important limits

The active compiler remains the legacy C bootstrap with its existing restricted grammar and C/GCC native backend. The new constructs are not yet integrated into the active compiler. No C source or backend implementation was expanded in this checkpoint.
