# Tk — AI quick reference

Current checkpoint: **v0.9.165**. The Tk-written driver compiles Tk
byte-identically (`make bootstrap`); the C11 bootstrap remains for the
first build and as reference. `tk build` emits native executables
directly, no C/cc/linker.

## Syntax that works today

```tk
#tk 0.1
#mode app

fn main()->i32 {
  var total:i32=0
  for i in 0..10 { total=total+i }
  let xs=[5,6,7]
  for x in xs { total=total+x }
  let message:str="total="+"done"
  out(message,total)
  ret 0
}
```

- `out(a,b)` prints space-separated on one line; `bol` prints
  `true`/`false`; `out()` prints a blank line.
- Compact spellings: `els`, `whl`, `ret`, `brk`, `cnt`, `bol`, `v0d`
  (legacy `else`/`while`/`return`/`break`/`continue`/`bool`/`void` also work;
  write `ret`, not `return`, in new code).
- Narrow integers `i8`/`i16`/`i32`/`u8`/`u16`/`u32` trap on
  out-of-range declaration, assignment, parameter, return and
  struct-field stores in every backend. Use `i64` for counters and
  packed values that can exceed the narrow range.
- `let` immutable, `var` mutable; typed functions. Lexical block
  scope: an inner `var`/`let` shadows the outer variable without
  overwriting it, and the outer binding returns at `}`. A
  declaration is visible only after its initializer, so inner
  `var x=x+1` reads the outer `x`. Use or assignment before
  declaration or after the block ends is a type error. `for` and
  match bindings live only in their body/arm and are immutable.
  Compound assignment (`+=` etc.) works inside explicit `fn` for
  plain, index, field, index-field and field-index targets.
- Integer arrays: literals, indexing, `len`, index assignment, `push`.
- Text file I/O: `fs.read`, `fs.write`, `fs.exists`; `len(text)`, `text[i]`.
- `for i in start..end`, `for i in start..=end step n`, `for x in array`.
  Loop variables are immutable; step zero is a runtime error.
- String concatenation/equality; integer overflow traps. Strings
  are immutable: `s[0]=72` is a type error. Structs/enums have no
  equality: compare fields or use `mtc`. `for c in "hi"` is a type
  error; iterate an array or a range.
- Top-level `const NAME:type=value` works in every backend; a
  local or parameter with the same name shadows it. Local `const`
  and duplicate `const` are type errors.
- `elif` works in script mode and in explicit `fn main` programs.
- Every path of a value function must `ret`: missing return on
  some path and bare `ret` in a value function are type errors.
  `fn main` takes no parameters and returns an integer or `v0d`.
- `argc()`/`argv(i)`/`env(name)`/`input()` exist. `argv` out of
  bounds and `str.slice` out of bounds trap with exit 1; guard
  with `argc()` and `len(text)`. `tk interp file.tk a b` passes
  `a`, `b` as `argv(1)`, `argv(2)`.
- `len(words[1])` on a string array, `box.items[1]`,
  `wrap.bag.items`, `points[0].y` read/write, `-point.x`,
  `!flag` and `var x:f64=3` (int converts to float) all work
  native and in the interpreter.
- Generics stage 1 (`fn id<T>(x:T)->T`, erased), option/result
  (`some`/`none`/`ok`/`err`, `is_some`, `unwrap` traps on
  none/err), nested arrays, maps stage 1, modules via `use`,
  and direct native code generation with byte-identical
  self-hosting bootstrap all exist today. Stdlib has 18 modules
  including json, csv, path, collections, heap and base64.
- Number literals: hex `0xFF`, binary `0b1010`, underscores
  `1_000_000`, float exponents `1e3`/`2.5e-1` (at most 15
  significant digits, exponent -15..15). `-9223372036854775808`
  is INT_MIN; larger integer literals are rejected. Shift counts
  must be 0..63 or the program traps. Chained comparisons
  (`3>2>1`), unknown string escapes, bare `push(...)` (assign the
  result) and assignment inside an expression are rejected.

## Commands

```sh
make && make test && make test-native
./build/tk check file.tk
./build/tk run file.tk
./build/tk build file.tk -o file.tke
./build/tk keywords
```

## Do not assume these exist yet

Methods, match expressions, module namespaces, generic structs,
generic payload typing for opt/res, FFI, TLS, window GUI, GPU
tensors, network package registry, debugger stepping. Windows
clean build and Winsock await laptop verification; macOS
`argc`/`argv`/`env` are rejected by codegen for now; ARM64/
Android/iOS are emulator/shape-verified, not hardware-run;
consoles are a PC prototype only.

