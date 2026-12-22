# Tk v0.9.0 — Compact Registry Runtime

## Implemented in Tk source

- Added `stdlib/compact.tk`, a Tk-written lookup layer for the 23 compact CLI
  command forms and 97 compact vocabulary forms.
- Each registered spelling maps to a stable, nonzero numeric ID in v0.9.
- Unknown spellings return ID `0`.
- Added `cli_known`, `vocab_known`, `cli_count`, and `vocab_count` helpers.
- Added `tests/compact_registry.tk`, which checks all 120 mappings, unknown
  values, and separation between the CLI and language-vocabulary namespaces.
- Integrated interpreter and native `.tke` registry tests into the Makefile.

## Not yet implemented

- The compiler command line still uses the v0.7 bootstrap commands. The short
  commands (`tk r`, `tk b`, `tk c`, `tk w`, etc.) are not yet active.
- The registry is currently a Tk source lookup table; it is not dynamically
  loaded from `.tkv` files because the language does not yet have file I/O or
  module loading.
- The compiler remains the C11 v0.7.0 bootstrap with its experimental native
  C backend. This release does not claim self-hosting or direct machine-code
  generation.

## Verification

Run `make test` and `make test-native`. The compact registry test should print
`Tk compact registry: PASS` in both interpreter and native execution.
