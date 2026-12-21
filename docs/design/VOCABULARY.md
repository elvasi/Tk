# Tk v0.8 language design — canonical vocabulary

**Status: design specification, not yet implemented by the v0.7 bootstrap.**

Tk uses one canonical spelling for each language operation. It does not keep multiple built-in synonyms for the same operation. This document defines the proposed v0.8 direction; it does not claim the current compiler accepts every spelling below.

## Design rules

1. One operation has one official name.
2. Frequent language words should be short, but not cryptic.
3. Names should be consistent across the language and standard library.
4. Related operations use a shared namespace or prefix, not unrelated synonyms.
5. New syntax must have parser, type rules, runtime/code-generation behavior, diagnostics and tests before it is called implemented.
6. Existing v0.7 code remains supported by the legacy compiler. Any breaking syntax change needs a documented migration path.

## Proposed core keywords

| Word | Single meaning | Status in v0.8 design |
|---|---|---|
| `fn` | Declare a function | Keep |
| `let` | Declare an immutable binding | Keep |
| `var` | Declare a mutable binding | Keep |
| `if` | Conditional branch | Keep |
| `else` | Alternative branch | Keep |
| `while` | Repeat while a condition is true | Keep |
| `for` | Iterate over a sequence/range | Add |
| `in` | Introduce an iteration source | Add |
| `break` | Exit the nearest loop | Add |
| `continue` | Skip to the next loop iteration | Add |
| `ret` | Return from a function | New canonical spelling; replaces `return` in new-style source |
| `use` | Import a module | Keep; module loading must be implemented |
| `struct` | Declare a product data type | Add |
| `enum` | Declare a tagged choice type | Add |
| `match` | Exhaustive pattern selection | Add |
| `true` | Boolean true literal | Keep |
| `false` | Boolean false literal | Keep |
| `as` | Explicit type conversion/cast | Add, with safety rules |
| `unsafe` | Mark an explicitly unsafe operation/block | Add only with defined safety semantics |
| `extern` | Declare an external ABI boundary | Add only with ABI rules |

This is a deliberately small starting set. A word is not reserved merely because it might be useful someday. Names for libraries, hardware facilities and tooling should usually be normal module/API names, not global keywords.

## Canonical built-ins and standard-library names

| Purpose | Canonical name | Avoid as duplicate aliases |
|---|---|---|
| Console output | `out(...)` | `print`, `echo`, `write` |
| Console input | `io.read_line(...)` | `input`, `read`, `get` as global synonyms |
| Length | `len(value)` | `size(value)`, `count(value)` when meaning the same length |
| Capacity | `cap(value)` | Do not conflate capacity with length |
| Append item | `list.push(value)` | `append`, `add` as duplicate names for the same list operation |
| Remove item by index | `list.remove(index)` | `delete`, `erase` as duplicate aliases |
| File read | `fs.read(path)` | Global `read(...)` |
| File write | `fs.write(path, data)` | Global `write(...)` |
| Allocate memory | `mem.alloc(size)` | Global `new(...)` unless it has a distinct object-construction meaning |
| Free memory | `mem.free(ptr)` | Global `delete(...)` |
| GPU work | `gpu.run(...)` | `gpu.execute(...)` as a synonym |

The API examples are proposals, not implemented v0.7 functions. Namespaces prevent unrelated operations from competing for generic words such as `read`, `write`, `run` and `free`.

## Type names

Use one compact, regular spelling:

- Signed integers: `i8`, `i16`, `i32`, `i64`, `i128`
- Unsigned integers: `u8`, `u16`, `u32`, `u64`, `u128`
- Floating point: `f16`, `f32`, `f64` (additional widths only where supported)
- Other primitives: `bool`, `char`, `str`, `bytes`, `void`
- Generic containers: `list<T>`, `map<K,V>`, `set<T>`, `opt<T>`, `res<T,E>`

`opt<T>` means a value may be absent. `res<T,E>` means an operation may succeed with `T` or fail with `E`. They are different concepts and must not be aliases.

## Naming conventions

- Functions and variables: `snake_case`.
- Types: `PascalCase`.
- Constants: `SCREAMING_SNAKE_CASE` only when a constant is module-level and public; local immutable values remain `let`.
- Module namespaces: short, meaningful names such as `fs`, `mem`, `net`, `gpu`, `math`.
- Avoid abbreviations that are ambiguous (`x`, `do`, `proc`, `cmd`) except for short local mathematical variables.

## Migration from v0.7

| v0.7 spelling | v0.8 canonical direction | Migration |
|---|---|---|
| `return` | `ret` | Replace in new-style source; legacy compiler remains unchanged until migration tooling exists |
| `print(...)` | `out(...)` | Replace; `print` should not remain a second built-in in the final language |
| `out(...)` | `out(...)` | Keep |
| `while` | `while` | Keep |
| `use` | `use` | Keep, but do not claim imports work until module resolution exists |

No silent aliases should be added to the final grammar. During a transition, a dedicated formatter/migrator may rewrite old source and report every change.

## Example — proposed v0.8 syntax

```tk
#tk 0.8
#mode app

use math

fn sum(values:list<i32>)->i32 {
    var total:i32=0
    for value in values {
        total=total+value
    }
    ret total
}

fn main()->i32 {
    let answer:i32=sum([10,20,30])
    out(answer)
    ret 0
}
```

This example illustrates the target style. The v0.7 compiler does not yet support `list<T>`, arrays, `for`, module loading or `ret`.

