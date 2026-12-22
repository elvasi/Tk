# Tk v0.9.24 — Region Allocator Arithmetic Model

- Added Tk-written arena alignment, allocation-end, capacity and reset validation arithmetic.
- Tests cover alignment, exact-capacity and overflow-safe capacity checks.
- Does not reserve heap memory or release regions; actual allocation primitives are absent.
