# Tk v0.9.27 — Type Registry Contract

- Defined append-only TypeDesc ID allocation, primitive reservation (0–12),
  first user type ID (13), capacity behavior and canonical interning keys.
- Added `compiler/type_registry_model.tk` and regression coverage.
- Specified compilation-local deterministic insertion and transactional
  metadata commit requirements.
- Dynamic TypeDesc storage remains blocked on Tk dynamic arrays and mutable
  indexed storage; this release does not claim a live registry.
