# Tk v0.9.15 — Expression Parser Control

## Added
- `compiler/parser_model.tk`: Tk-written Pratt/precedence-climbing control rules.
- Prefix classification for identifiers, numeric/string literals, boolean literals, unary operators and parenthesized groups.
- Infix continuation decisions using minimum binding power.
- Correct RHS minimum precedence for left- and right-associative operators.
- Terminator and closing-parenthesis classification.
- Standalone regression tests in `tests/parser_model.tk`.
- `make parser-model` and `make parser-model-native` targets.

## Important boundary
This is parser-control logic, not a complete parser. It does not scan a source file, consume a token stream, allocate a token array, construct an AST, or replace the legacy parser in `src/tk.c`. Module loading is still unavailable, so the standalone test intentionally includes the Tk-written precedence helpers.

No C source was changed. The existing C bootstrap and GCC native backend remain temporary legacy dependencies.
