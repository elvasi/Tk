# Tk v0.9.103 release checkpoint

## Scope

Canonical grammar/vocabulary synchronization and duplicate front-end registry removal.

## Registry contract

| Registry | Count | Compatibility |
|---|---:|---|
| Keywords | 27 | Compact canonical spellings; old IDs 1–10 retained |
| Operators | 30 | Existing IDs 1–22 retained; additions 23–30 |
| Punctuation/pattern markers | 11 | Existing IDs 1–10 retained; `_` receives ID 11 |
| Token kinds | 9 | Separate metadata registry; no lexeme mapping |

## Changes

- `spec/TK-1.0.ebnf` now uses compact vocabulary spellings and includes match, bitwise, compound assignment, range, and cast grammar.
- `vocab/core.tkv` contains every quoted word used by the grammar, including boolean literals, `usize`, and `_`.
- `compiler/front_end_tables.tk` is the only lexeme-to-ID mapping source.
- `compiler/token_model.tk` now stores token-kind metadata only.
- Removed `compiler/keyword_table.tk`, `tests/frontend_contract.tk`, and their redundant Makefile targets.

## Verification performed in this environment

- `make CFLAGS='-std=c11 -O2 -Wall -Wextra -Wpedantic -Werror' test` — PASS.
- `make CFLAGS='-std=c11 -O2 -Wall -Wextra -Wpedantic -Werror' test-native` — PASS.
- Canonical registry self-test — PASS (27 keywords, 30 operators, 11 punctuation/pattern entries).
- Generated-native canonical registry and token-kind tests — PASS.
- Generated project status reports version `0.9.103`, 75 status records, and `V1_RELEASE_READY false`.

## Not verified

- Windows/MSYS2 execution of v0.9.103 has not been run in this environment. The earlier v0.9.100 Windows test does not prove this release.
- The compact grammar is not integrated into the active C bootstrap parser.
- No real heap allocation, mutable byte payload, file I/O, IR, PE32+/ELF writer, or independent compiler was added in this release.

## Release decision

v0.9.103 is a verified Linux development checkpoint, not a v1.0 release candidate.
