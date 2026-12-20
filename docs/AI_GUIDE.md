# Tk v0.2 — AI quick reference

## Current status

Tk v0.2 is an experimental C11 bootstrap containing a lexer, parser, AST and tree-walking interpreter. It is not self-hosting and does not generate native machine code.

## Canonical syntax in this subset

```text
fn function_name(a:i32,b:i32)->i32 {
  return a+b
}

fn main()->i32 {
  let fixed:i32=10
  var changeable:i32=20
  changeable=changeable+fixed
  if changeable>20 {
    out("value:",changeable)
  } else {
    out("small")
  }
  return 0
}
```

## Semantics currently implemented

- `let name[:type] = expression`: immutable local variable.
- `var name[:type] = expression`: mutable local variable.
- `name = expression`: assignment to an existing mutable variable.
- Function arguments are immutable local bindings.
- Blocks introduce lexical scopes.
- `return expression` exits the current function.
- `if condition { ... } else { ... }` selects a branch.
- `out(...)` and `print(...)` write arguments separated by spaces and end with a newline.
- Integer and floating-point arithmetic, comparisons, `&&`, `||`, unary `-` and `!` are interpreted.
- String literals support `\\n`, `\\t`, `\\r` and escaped characters.

## Commands

```text
tk tokens file.tk
tk check file.tk
tk run file.tk
```

## Do not assume these features exist

Static type checking, ownership/borrowing, automatic memory management, loops, arrays, structs, enums, modules, native code generation, `.tke`, TAI, GPU, neural networks and operating-system development are not implemented in this version.

## AI coding rules

1. Use only the syntax listed above when targeting v0.2.
2. Do not invent library functions beyond `out` and `print`.
3. Keep functions explicitly declared with `fn`.
4. Use `let` for immutable and `var` for mutable variables.
5. Test generated programs with `tk check` and `tk run`.
6. Treat type annotations as documentation for now; they are not yet checked.

## v0.3 compiler interface

- `tk check file.tk`: lexes, parses and runs the current conservative primitive type checker.
- `tk ast file.tk`: emits JSON with program/version and function names, parameter names/types and return types. This is a signature summary, not a complete recursive AST.
- `TK-T001` diagnostics include source line/column and expected/received type information.

The JSON output is generated from the same parsed function representation as the compiler; it is not a second source of truth.
