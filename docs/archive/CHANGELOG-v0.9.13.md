# Tk v0.9.13 changelog

## Added
- `compiler/operator_model.tk`: Tk-written operator classification with 16 stable IDs.
- Longest-match recognition for seven two-byte operators.
- Explicit distinction between a valid operator pair, an unmatched second byte, and a comment opener.
- `tests/operator_model.tk` for standalone regression checks.
- Interpreter and native test integration.

## Engineering notes
- No C source was changed and no new C feature was added.
- The operator model is not yet imported by the active compiler because module loading is still unavailable.
- The bootstrap compiler remains C11 v0.7.0 and native `.tke` generation still uses the temporary C/GCC backend.
- No speed improvement is claimed.
