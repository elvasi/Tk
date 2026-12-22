# Tk native executable backend

## What `.tke` means

`tk build program.tk` produces a native executable with the `.tke` extension. The executable is built for the host operating system and CPU architecture: for example, a Windows x64 build produces a Windows PE executable, while a Linux x64 build produces an ELF executable. The extension does not make one binary portable across operating systems.

## Build commands

```sh
./build/tk build examples/math.tk
./examples/math.tke

./build/tk build examples/math.tk -o build/math.tke
./build/math.tke
```

On Windows/MSYS2 UCRT64, the compiler executable is `build/tk.exe`; the generated program still uses the `.tke` extension.

## Current implementation

The C11 bootstrap parses and type-checks Tk source, emits a temporary C translation unit, and invokes the host `cc` compiler to produce a native executable. The temporary C file is removed after compilation. This is a real native executable, not an interpreter launcher and not a renamed copy of the Tk compiler.

The C compiler is a temporary bootstrap dependency. The long-term goal remains a Tk-owned native code-generation backend and eventually a self-hosting compiler.

## Supported subset

- Functions with explicitly typed parameters and primitive return types.
- `main()` with no parameters.
- `let` and `var` local variables.
- `i8`/`i16`/`i32`/`i64` and unsigned integer spellings. Storage is a common signed 64-bit C integer, but narrow types (`i8`/`i16`/`i32`/`u8`/`u16`/`u32`) are range-checked at runtime on declaration, assignment, parameter passing, return, struct-field and enum-payload stores, in both the C reference interpreter and generated C: an out-of-range store traps with `integer overflow`. Array elements are untyped and not narrow-checked yet.
- `f32`/`f64` (currently represented as C `double`).
- `bool` and `str`.
- Arithmetic, comparisons, logical operators and unary operators.
- Function calls, `if`/`else`, `while` loops, `brk`/`cnt` (break/continue), blocks and `ret` (canonical; `return` is a supported legacy alias).
- Integer arrays: literals, indexing, `len`, printing, index assignment, and `push`. Access is bounds-checked; generic and nested arrays are not implemented yet.
- Text file I/O: `fs.read(path)`, `fs.write(path,text)`, and `fs.exists(path)`. Reads validate UTF-8; `len(text)` is byte length and `text[i]` is a bounds-checked byte.
- `out(...)` and `print(...)` as simple console output statements.
- String equality/inequality and concatenation.
- `for` loops over ranges (`..`, `..=`, optional `step`) and integer arrays.

## Current limitations

- Requires a host C compiler named `cc` on PATH (GCC or Clang).
- Builds only for the host OS/CPU; cross-compilation options are not implemented.
- The numeric type checker does not enforce exact integer widths at compile time; narrow range enforcement is a runtime trap (above), and not all conversion rules are checked.
- File I/O is text-only in this subset: no byte buffers, file handles, directories, atomic replacement, or recoverable `res` errors yet.
- Structs, enums, match, generics, modules, ownership, async, GPU and Tk AI libraries are not supported by this backend yet.
- No independent Tk runtime/standard library is shipped yet.

If a source construct is not supported, the compiler should stop with `TK-B004` rather than silently produce an incorrect executable.

