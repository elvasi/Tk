# RESOLVED — historical bug report (v0.9.104)

All items below were fixed in v0.9.105–v0.9.111. Kept only as a record; do not treat as current bugs. See docs/CHANGELOG-v0.9.111.md.

# Tk v0.9.104 — bug hunt report

Tested by building v0.9.104 and running adversarial programs against
`tk run` (interpreter) and `tk build` (native). `make test` passes;
the cases below are not covered by the current suite.

## Critical

### 1. Interpreter crashes on `INT64_MIN / -1` and `INT64_MIN % -1`
```tk
fn main()->i32 { let x:i64=-9223372036854775807-1 out(x/-1) return 0 }
```
Interpreter dies with SIGFPE (exit -8), no diagnostic. The native
backend already guards this (`tk_div_i64`/`tk_mod_i64`) and reports
"integer overflow" — the interpreter needs the same check. Note the
native modulo guard checks only zero divisor; `LLONG_MIN % -1` is
also UB in C and should be guarded there too.

### 2. Signed integer overflow silently wraps (C undefined behaviour)
`9223372036854775807 + 1` prints `-9223372036854775808`;
`4611686018427387904 * 4` prints `0`; negating INT64_MIN and
subtracting below INT64_MIN also wrap. In C this is UB, so an
optimising compiler may do anything. Decide the language rule
(trap like division, or defined wrap) and implement it with
`__builtin_*_overflow` checks in both interpreter and generated C.

## High

### 3. Missing return is not caught; `void` leaks into typed code
```tk
fn f()->i32 { let x:i32=1 }
fn main()->i32 { let y:i32=f() out(y) return 0 }
```
Runs and prints `void`. The type checker must require a return on
all paths for non-void functions, and `void` must not be assignable.

### 4. Duplicate function definitions silently accepted
Two `fn f()` definitions run with the first one winning. Should be
a duplicate-definition diagnostic, like duplicate variables.

### 5. Oversized integer literals silently clamp
`out(99999999999999999999999)` prints `9223372036854775807` with no
error. Also `-9223372036854775808` prints `-9223372036854775807`
(off by one, because the positive literal clamps before negation).
Lexer should diagnose out-of-range literals (strtoll errno check).

### 6. Runtime errors print `void` before the error
`out(5.5 % 2)` and `out(1.0/0.0)` print `void` to stdout, then the
TK-R001 error. A failed expression should not produce output.

## Medium

### 7. Unknown string escapes silently drop the backslash
`"a\qb"` prints `aqb`; `"a\0b"` prints `a0b`. Either support `\0`
or diagnose unknown escapes.

### 8. `use` statement breaks following code
`use math` before `fn main()` reports "program must define
fn main()" — the parser appears to consume too much. Either parse
`use` correctly or reject it with a clear not-implemented error.

### 9. UTF-8 BOM at file start is rejected
A file saved with a BOM (common from Windows editors) fails with
three "unexpected character" errors. Skip EF BB BF in the lexer.

### 10. Float literal overflow becomes `inf` silently
`out(1e999)` prints `inf`. Consider a diagnostic or documented rule.

## Already handled well (verified)
Immutable assignment, type mismatches, arity, unknown names,
duplicate variables, shadowing, condition types, reserved keywords,
unterminated string/comment, recursion depth limit, empty program,
trailing garbage, short-circuit and exact i64 comparison (v0.9.104).

