# Tk v0.9.14 changelog

## Added
- `compiler/precedence_model.tk`: Tk-written expression precedence and associativity model.
- Eight ordered precedence levels covering assignment, logical, equality, relational, additive, multiplicative and prefix operators.
- Binary/unary operator classification and precedence comparison helpers.
- `tests/precedence_model.tk` regression suite.
- Interpreter and native `.tke` test integration.

## Scope and limitations
- This is a front-end model, not an active parser change.
- The current parser remains legacy; module loading, whole-file token storage, arrays and IR are still unavailable.
- No C source was changed and no new C feature was added.
- The temporary native backend still uses C/GCC.
- No runtime speed improvement is claimed.
