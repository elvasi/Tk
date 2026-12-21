# Tk v0.9.115 — structs, enums, match

```tk
stc Point { x:i32, y:i32 }
enm Shape { Circle(i32), Square, Hidden }

var p:Point = Point{x:3, y:4}
p.x = p.x + 1
out(p)                       // Point{x: 4, y: 4}

mtc Shape.Circle(5) {
  Circle(r) => { out("circle radius", r) }
  Square => { out("square") }
  Hidden => { out("hidden") }
}
```

- `stc`/`struct` declarations with typed fields; literals must set every
  field exactly once; field access and field assignment (mutable vars only);
  structs can be parameters, return values, and printed.
- `enm`/`enum` tagged unions; variants with one payload or none;
  `Shape.Circle(5)` / `Shape.Square` construction; printed as written.
- `mtc`/`match` statements with payload binding and `_` wildcard;
  exhaustiveness, duplicate arms, unknown variants, and payload binding
  mistakes are type errors. A match whose arms all return satisfies
  missing-return analysis.
- Compact spellings `stc`, `enm`, `mtc` are generated into the alias table
  by the Tk generator, like `els`/`whl`/`ret`.
- Works in interpreter and native backend (C struct/union lowering);
  regression test plus invalid-field, non-exhaustive-match, and
  unknown-variant checks are wired into both suites.

Limits: no methods, generics, nested patterns, match expressions, or
struct/enum equality (use `match`); native enum payloads are
int/float/bool/str in this subset.
