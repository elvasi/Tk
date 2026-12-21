# Tk v0.9.116 — Tk-written parser

Independence step: Tk now parses Tk.

- Added `compiler/parser.tk`, written in Tk, importing the Tk-written
  scanner as a module and consuming its packed token array.
- It validates the active grammar: directives, `use`, `fn` (including
  forward declarations and `var` parameters), `stc`, `enm`, blocks,
  `let`/`var`, `if`/`els`, `whl`, `for` ranges/arrays, `mtc` arms,
  `ret`/`brk`/`cnt`, assignments, calls, indexing, field access, struct
  literals, arrays, and binary/unary expressions.
- It counts AST nodes by kind (functions, structs, enums, vars, ifs,
  whiles, fors, matches, returns, calls, binary ops, blocks) and reports
  the first parse error with line and column.
- Self-test parses its own source (3,146 tokens, 28 functions, 0 errors),
  the scanner source, hello, and the structs/enums/match example, and
  rejects a broken program. Same result in interpreter and native runs.
- Language additions that made it possible: forward declarations
  (`fn name(...) -> type;`) and mutable parameters (`var p:Parser`).

Limits: node counts, not a retained AST tree yet; no precedence tree,
type checking, or code generation in Tk yet. The C bootstrap still parses
programs for execution. Next: retain AST nodes, then a Tk type checker.
