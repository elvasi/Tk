# Tk v0.8.5 — compact vocabulary milestone

- Added a versioned compact core vocabulary registry in `vocab/core.tkv`.
- Added a compact CLI registry in `vocab/cli.tkv`.
- Defined short official forms for language concepts, common APIs, types and tooling.
- Included the requested distinct mappings: `tm` (time), `mey` (money), `pw` (power), `plw` (plow).
- Added compact CLI command and flag specification.
- Added uniqueness, stability, namespace and tokenizer-measurement rules.
- Added a compact Tk example using syntax supported by the current bootstrap.

## Not implemented in this release

- The compiler still reports v0.7.0 and uses the legacy C11 bootstrap.
- `tk w`, `tk wa`, `tk ws`, `tk wc` and the other short CLI forms are specifications only.
- Proposed keywords such as `ret`, `els` and `whl` are not accepted by the current compiler.
- No compiler implementation was changed in C or another language.
- No claim is made that the registry reduces model tokenizer counts until measured.
