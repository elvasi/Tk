# Getting started with Tk

Tk is a research-preview language: one small native binary, script
mode for quick programs, and the same compiler written in Tk itself.
This guide uses only commands that exist today.

## 1. Get the driver

No GitHub Release is published yet, and `release/` in git contains
only notes and checksums, not binaries. Build from source on Linux:

```sh
make            # C bootstrap 0.7.0 -> build/tk (reference, old -o syntax)
make bootstrap  # Tk-written driver 0.9.165 -> build/tk_stage1
./build/tk_stage1 --version
```

`make` alone gives the old C bootstrap, whose build syntax is
`./build/tk build hello.tk -o hello.tke`. The Tk driver uses
positional output: `tk build hello.tk [output]`. Once a Release is
published, download `tk-linux` or `tk-windows.exe` and use it in
place of `./build/tk_stage1` (see RELEASING.md).

On Windows, use the ready `tk.exe` and run it from Command Prompt in
the folder that holds it. Double-clicking a console program opens and
closes the window too fast to read.

Check the install:

```sh
tk --version
tk doctor
tk keywords
```

## 2. First program (script mode)

Save as `hello.tk`:

```tk
name = "elvasi"
for i in 1..4
    out(name, i)
```

Run it:

```sh
tk run hello.tk
tk interp hello.tk
tk check hello.tk
```

`tk run` compiles to native code and runs it. `tk interp` runs the
Tk-written interpreter. Both should print the same lines.

## 3. Build an executable

```sh
tk build hello.tk          # writes hello.tke (Linux)
./hello.tke
tk build hello.tk hello.exe   # Windows PE
tk build hello.tk hello.mac   # macOS Mach-O, stage 1
tk build hello.tk hello.arm   # ARM64 ELF, stage 5 subset
```

Honest status: Linux is verified. Windows programs run on a real
laptop, but the clean build-on-Windows test is still pending.
macOS and ARM64 outputs are not yet run on real Apple/ARM hardware.

## 4. Typed program

Script mode is optional. The explicit form names types:

```tk
fn fib(n:i64)->i64 {
  if n<2 { ret n }
  ret fib(n-1)+fib(n-2)
}
fn main()->i32 {
  out(fib(10))
  ret 0
}
```

## 5. Use the standard library

```tk
use "../stdlib/json.tk"
fn main()->i32 {
  let doc:str=json_object1("lang", json_string("Tk"))
  out(doc)
  out(json_get_string(doc, "lang"))
  ret 0
}
```

Modules today: `math`, `json`, `csv`, `collections`, `random`,
`time`, `text`, `canvas`, `framebuffer`, `http`, `tensor`, `bitops`,
`bytecell`, `u128`, `utf8_stream`. See `stdlib/README.md` and the matching
files in `examples/`.

## 6. Everyday commands

```sh
tk tokens hello.tk     # token list
tk ast hello.tk        # syntax tree summary
tk fmt hello.tk        # trailing whitespace + final newline only
tk test hello.tk       # check + build + run
tk debug hello.tk      # statement trace (stage 1)
tk repl                # small integer-expression REPL with variables
tk pkg init            # create tk.pkg + main.tk
tk pkg build           # build the manifest entry
tk suite               # driver test suite, written in Tk
```

## 7. Editor

TkForge is the VS Code extension in `editors/vscode/`: syntax
highlighting, snippets, autocomplete, hover, outline,
go-to-definition, diagnostics, and Run/Build/Check/Debug/Format
commands. Install the `.vsix` package from VS Code.

## Limits to know first

- Research preview, not production. No window GUI, no TLS, no GPU.
- Floats print with three decimals.
- Assign a function result before `len(...)`:
  `var xs:array=list_unique(values)` then `len(xs)`.
- Registry words without syntax yet (`stack`, `target`, `test`,
  `lock`, `step`) are ordinary names today; only active syntax
  words (`fn`, `var`, `ret`, `some`, ...) cannot be names.
- Narrow integers (`i8`/`i16`/`i32`/`u8`/`u16`/`u32`) trap when a
  stored value is out of range; use `i64` for big counters.
- Write `ret`, not `return`: `return` still works as a legacy alias,
  but `ret` is canonical.
