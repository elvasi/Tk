# Tk v0.9.106 — correctness and compact spellings

- Parser now accepts the canonical compact spellings `els`, `whl`, `ret` and the compact types `bol` and `v0d`, alongside the legacy long forms. Example: `examples/compact.tk`.
- Missing return: a non-void function that does not return on all paths is rejected at type-check time.
- Unknown string escapes (for example `\q`) are now parse errors instead of silently dropping the backslash. Supported escapes: `\n`, `\t`, `\r`, `\\`, `\"`.
- Signed integer overflow now traps with a runtime error in both the interpreter and generated native code: addition, subtraction, multiplication, negation, and `INT64_MIN / -1` / `% -1`.
- UTF-8 BOM at the start of a source file is accepted.
- Out-of-range integer and float literals are parse errors instead of silently clamping to infinity or the maximum value.
- `use` declarations now emit `TK-W001` warning that imports are not implemented yet, instead of being silently ignored.
- Duplicate function definitions are rejected.
- GUI calculator removed from the bootstrap compiler; `.gitignore` and `.gitattributes` added.

Full regression suite: `make test` passes (95 PASS).
