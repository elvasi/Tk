# Tk v0.9.36 — Bitwise operator front-end contract

## Scope of this checkpoint

This checkpoint expands the Tk-written operator registry and precedence specification to include `<<`, `>>`, `&`, `|`, `^`, and `~`. Existing operator IDs 1–16 remain stable; new IDs 17–22 are appended. The precedence model now defines twelve levels, including separate logical and bitwise precedence.

## Verification

- Operator-ID model tests cover all six bitwise spellings.
- Longest-match tests distinguish `&&` from `&`, `||` from `|`, and recognize shifts.
- Precedence tests cover bitwise ordering, shifts, associativity and unary `~`.
- The full bootstrap interpreter and native regression suites are run for this checkpoint.

## Important implementation boundary

This is a Tk-written front-end contract update, **not yet active language support**. The legacy C bootstrap lexer recognizes shift and bitwise tokens, but its active Pratt precedence table and expression evaluator do not yet parse/evaluate them. The current project constraint is to keep new compiler functionality Tk-owned; therefore this checkpoint does not modify `src/tk.c`. Active compiler integration remains pending until the Tk-native lexer/parser/IR path can consume this contract.
