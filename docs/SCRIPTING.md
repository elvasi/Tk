# Tk scripting guide

Script mode is Tk's Python-like surface: top-level code, inferred
types, indentation blocks, and compact keywords. The same file can
grow into a typed program later; the compiler is identical.

## Top-level code

No `fn main` wrapper is needed:

```tk
total = 0
for i in 1..6
    total += i
out(total)
```

Bare assignment declares a variable. `+=`, `-=`, `*=`, `/=` and
`%=` work on plain variables, array elements and struct fields.

## Indentation and branches

Blocks can use indentation instead of braces. `elif` chains branches:

```tk
score = 85
if score >= 90
    out("A")
elif score >= 70
    out("B")
els
    out("C")
```

Loops: `for i in 0..10`, `for i in 0..=10 step 2`,
`for x in values`, and `whl condition`. `brk` breaks, `cnt`
continues.

## Functions without type noise

```tk
fn dbl(n)
    ret n*2
out(dbl(21))
```

Parameter and return types are inferred in script mode. Typed
signatures (`fn dbl(n:i64)->i64`) always work and are the form the
compiler itself uses.

## Lists, maps, text

```tk
words = ["tk", "rust", "tk"]
hits = 0
for w in words
    if w == "tk"
        hits += 1
out(hits)
out(len(words))
```

Strings support `+` concatenation, indexing (`word[0]` is a byte
code), and `str.slice`, `str.find`, `str.contains`, `str.starts`,
`str.ends`. Files use `fs.read`, `fs.write`, `fs.exists`,
`fs.read_bytes`, `fs.write_bytes`. `input()` reads one line,
`argv(i)` and `env(name)` read the process environment.

## Standard library scripts

```tk
use "../stdlib/collections.tk"
use "../stdlib/random.tk"
fn main()->i32 {
  let values:array=[5, 2, 8, 2, 1]
  var sorted_values:array=list_sort(values)
  out(sorted_values[0])
  var rng:Rng=rng_new(42)
  rng=rng_next(rng)
  out(rng_range(rng, 1, 6))
  ret 0
}
```

Library use is typed today: a script body combined with `use`
imports does not compile yet, and script inference is
initialiser-based. The tested shape is the one above.
The examples are the tested reference for each module:
`json`, `collections`, `random`, `time`, `stdlib_math`, `canvas`,
`http_server`, `tensor`, `game_guess`, `website`.

## Script or typed?

- Script mode: quick tools, games, generators, learning.
- Typed mode: libraries, the compiler, anything long-lived.
- Both compile to the same native code; script mode is syntax,
  not a slower runtime. `tk interp` also accepts both.

## Known script limits

- A script body plus an explicit `fn main` in one file is not
  supported; pick one shape. A script body plus `use` imports
  also does not compile yet; library programs use `fn main`.
- Inference is initialiser-based, not full type inference.
- The C reference interpreter does not do script mode; the Tk
  driver (`run`, `interp`, `check`, `test`) does.
