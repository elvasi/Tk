# Tk v0.9.32 — Byte Buffer Invariants

- Added byte-buffer length/capacity invariants, reserve target calculation, append overflow checks, remove/slice span validation and compact target rules.
- Added interpreter and native `.tke` regression coverage.
- Byte payload allocation, mutation and copying are not yet implemented in the active runtime.
