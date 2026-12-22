# Tk v0.9.31 — Checked Storage Planning

- Added pure-Tk capacity growth planning with bounded doubling and overflow guards.
- Added checked count × stride calculations, append-capacity planning, indexed byte offsets, range validation and copy-span validation.
- Added interpreter and native `.tke` regression coverage.
- This is a storage arithmetic model; it does not allocate mutable runtime buffers.
