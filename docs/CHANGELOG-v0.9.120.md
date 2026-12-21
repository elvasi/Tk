# Tk v0.9.120 — Tk-written type checker (first stage)

Independence: `compiler/type_checker.tk`, written in Tk, imports the Tk
parser and walks its AST tree. It checks: exactly one `fn main`, no
duplicate function definitions (forward declarations are node kind 16 and
do not count), and every return/variable/match sits inside a function.

Proof: it checks the parser (25 functions, 2,254 AST nodes), the scanner
(19 functions, 1,754 nodes), itself (6 functions, 370 nodes) and hello
with zero type errors, and rejects missing/duplicate main samples. Same
in interpreter and native paths.

Honest limit: structural checks only; expression types, scopes and
return-type checking are the next stages. The C bootstrap still
type-checks programs for execution.
