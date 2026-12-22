# Tk v0.9.35 — Five-Version Engineering Checkpoint

## Included

- v0.9.31 checked dynamic-storage planning.
- v0.9.32 byte-buffer metadata and operation invariants.
- v0.9.33 UTF-8 string metadata and scalar-range rules.
- v0.9.34 TypeTable pool budgeting and append transaction checks.
- v0.9.35 region checkpoint, epoch and aligned-allocation rules.

## Verification

- `make test`: PASS on Linux x86-64.
- `make test-native`: PASS on Linux x86-64.
- Windows/MSYS2: not verified in this environment.

## Explicit limitations

These additions are pure-Tk executable models. The active bootstrap runtime still does not provide general dynamic arrays, mutable indexed storage, heap allocation, UTF-8 decoding, a real dynamic TypeTable, or ownership enforcement. No claim is made that these facilities are integrated into the active parser, type checker or runtime.
