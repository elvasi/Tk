# Tk v0.9.54 development changelog

## Canonical 64-bit masks and signed field extraction

- Added `tk_i64_bit_mask(start, width)` for checked 1–64-bit masks, including masks crossing the 32-bit limb boundary and the 63-bit sign-boundary case.
- Added `tk_i64_bit_extract_signed(value, start, width)`, which extracts a field and sign-extends from the selected field's highest bit.
- Reused the canonical mask helper in unsigned field extraction and replacement to reduce duplicated mask logic.
- Added tests for full-width masks, sign-bit masks, 63-bit masks, positive and negative 8-bit fields, and invalid field ranges.

## Limitations

Invalid mask and extraction ranges use the signed minimum sentinel, which is also a valid bit pattern. Callers must validate ranges when an unambiguous error is required. Native bitwise lowering and active compiler integration remain pending.

## Verification

- `make test`: PASS
- `make test-native`: PASS
- Linux x86-64; Windows/MSYS2 not verified
