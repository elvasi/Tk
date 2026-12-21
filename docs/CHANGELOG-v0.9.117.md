# Tk v0.9.117 — everyday tools (AI feedback fixes)

Fixes from actually writing the scanner and parser in Tk:

- **String tools**: `str.slice(s, start, end)`, `str.contains`,
  `str.starts`, `str.ends`, `str.find` (byte index or -1), bounds-checked,
  in interpreter and native backend.
- **Constants**: top-level `const LIMIT:i32 = 42`, usable everywhere,
  type-checked, emitted as native globals.
- **Field-index assignment**: `bag.items[1] = 99` now parses and works.
- **Fewer reserved words**: only active keywords and compact spellings are
  reserved. Future vocabulary (`move`, `async`, ...) can be used as names
  until the feature ships.

Regression test `tests/everyday_tools.tk` covers all four in both suites.
