# Tk v0.9.33 — String Metadata Foundations

- Added UTF-8 string metadata rules separating byte length from Unicode scalar count.
- Added scalar-range validation, checked concatenated byte/scalar counts and legal UTF-8 code-unit width checks.
- Added interpreter and native `.tke` regression coverage.
- No UTF-8 decoder, byte-content validator, or string payload storage is implemented yet.
