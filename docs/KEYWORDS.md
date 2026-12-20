# Tk v0.7 — 100-word keyword registry

The compiler contains exactly 100 unique reserved words. Ten are active in the v0.7 grammar; the remaining 90 are reserved names for future syntax. Reserved does not mean implemented.

## Active in v0.7

| Keyword | Meaning |
|---|---|
| `fn` | Function declaration |
| `let` | Immutable local declaration |
| `var` | Mutable local declaration |
| `if` | Conditional branch |
| `else` | Alternative branch |
| `while` | Condition-controlled loop |
| `return` | Return from function |
| `use` | Import declaration syntax (module loading is not implemented) |
| `true` | Boolean true literal |
| `false` | Boolean false literal |

## Reserved for future language features

| Area | Keywords |
|---|---|
| Control flow | `for`, `in`, `break`, `continue`, `match`, `case`, `default`, `when`, `loop`, `until`, `then`, `yield`, `defer` |
| Errors and results | `try`, `catch`, `finally`, `throw`, `panic`, `recover`, `outcome`, `option`, `some`, `none`, `success`, `err` |
| Types | `struct`, `enum`, `union`, `type`, `trait`, `impl`, `where`, `self`, `Self` |
| Memory and safety | `mut`, `const`, `static`, `ref`, `move`, `copy`, `shared`, `alloc`, `free`, `arena`, `stack`, `heap`, `unsafe`, `safe` |
| Concurrency | `volatile`, `atomic`, `thread`, `async`, `await`, `spawn`, `parallel`, `mutex`, `lock`, `unlock`, `channel`, `select` |
| Modules and visibility | `module`, `import`, `export`, `package`, `public`, `private`, `protected`, `internal` |
| Interoperability | `extern`, `link`, `abi` |
| Optimization | `inline`, `noinline`, `comptime`, `compile`, `runtime` |
| Numeric and hardware | `vector`, `simd`, `gpu`, `kernel`, `device`, `asm` |
| Build and tooling | `target`, `feature`, `debug`, `release`, `test`, `bench` |
| Metaprogramming | `reflect`, `macro` |

## Why reserve words now?

- Give AI tools a stable, machine-queryable vocabulary.
- Prevent future syntax from colliding with existing identifiers.
- Make language feature planning explicit and auditable.
- Let `tk keyword <word>` explain each term without loading the entire language manual.

The registry is deliberately not 100 active grammar features. Implementing syntax without type rules, runtime behavior, diagnostics and tests would create misleading language features.
