# Tk v0.9.124 — Tk-written interpreter, first stage

`compiler/interpreter.tk` executes Tk programs in Tk, using the
Tk-written scanner. Subset: integer/boolean values, variables,
assignment, if/els (including else-if), whl, for ranges with step and
inclusive bounds, brk/cnt, ret, out, and recursive calls to user
functions with integer parameters.

Proof, same in interpreter and native paths: arithmetic precedence
(2+3*4=14), loop sum (45), recursive fib(10)=55, while+brk (42),
for+step+cnt (26).

Limits: no strings, arrays, structs, enums, match or modules yet;
host call-depth limit bounds interpreted recursion. The C bootstrap
still runs programs for real.

Pipeline now: scanner, parser, type checker and interpreter exist in
Tk. Code generation is the last big C piece.
