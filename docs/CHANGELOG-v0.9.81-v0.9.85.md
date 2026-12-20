# Tk v0.9.81–v0.9.85

## Incremental UTF-8 scalar validation

Added `stdlib/utf8_stream.tk`, implemented in Tk. The caller supplies one byte at a time; the decoder returns a compact integer state containing the partial scalar, remaining continuation count, and first-continuation constraint mode.

### Supported
- ASCII and valid 2-, 3-, and 4-byte UTF-8 scalar decoding.
- Incremental state across calls, with no buffer allocation.
- Scalar extraction after a complete sequence and EOF/finalization checks.
- Rejection of invalid lead bytes and continuation bytes.
- Rejection of overlong forms, UTF-16 surrogate values, code points above U+10FFFF, and truncated sequences.

### Verification
- `make test`: runs the UTF-8 module through the Tk interpreter.
- `make test-native`: builds and executes its `.tke` form.

### Explicit limitation
The caller must supply bytes. This does not read source files, provide dynamic storage, or integrate the UTF-8 decoder into the active compiler lexer. The active compiler remains the legacy C bootstrap.
