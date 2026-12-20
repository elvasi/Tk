# Tk v0.9.34 — TypeTable Storage Budget

- Added checked storage budgeting for the canonical 16-byte `TypeDesc`, 12-byte `FieldLayout`, and separate 16-byte metadata pool.
- Added primitive seed, append transaction, metadata reference and field-span checks.
- Added interpreter and native `.tke` regression coverage.
- This does not yet allocate or mutate a dynamic TypeTable or perform actual type interning.
