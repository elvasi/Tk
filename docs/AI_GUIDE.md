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

- Compact spellings: `els`, `whl`, `ret`, `brk`, `cnt`, `bol`, `v0d`
  (legacy `else`/`while`/`return`/`break`/`continue`/`bool`/`void` also work;
  write `ret`, not `return`, in new code).
- Narrow integers `i8`/`i16`/`i32`/`u8`/`u16`/`u32` trap on
  out-of-range declaration, assignment, parameter, return and
  struct-field stores in every backend. Use `i64` for counters and
  packed values that can exceed the narrow range.
- `let` immutable, `var` mutable; typed functions; blocks are scopes.
- Integer arrays: literals, indexing, `len`, index assignment, `push`.
- Text file I/O: `fs.read`, `fs.write`, `fs.exists`; `len(text)`, `text[i]`.
- `for i in start..end`, `for i in start..=end step n`, `for x in array`.
  Loop variables are immutable; step zero is a runtime error.
- String concatenation/equality; integer overflow traps.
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

Methods, match expressions, module namespaces/packages, generics, `opt`/`res` types,
generic/nested arrays, maps, byte buffers, command-line arguments, FFI,
direct native code generation, self-hosting. Windows/MSYS2 is unverified.

