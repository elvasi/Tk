# Tk v0.9.165 research preview

Self-hosting Tk compiler: bootstrap byte-identical (stage1 == stage2).
16,185 Tk lines in 169 files, 96.1% of Tk+C lines; compiler 9,757 Tk
lines in 29 files; C bootstrap 659 lines for the first build and
reference only.
41 examples, 15 stdlib modules, 32 current docs plus 14 design notes
and 100 archived per-version records (docs/INDEX.md).

New in v0.9.165: external-review fixes.

- Narrow integer types (i8/i16/i32/u8/u16/u32) are range-checked on
  declaration, assignment, parameter passing, return and
  struct-field stores in native x86-64, ARM64, the Tk interpreter,
  the C reference interpreter and generated C. The review case
  `var x:i32=2147483647; x=x+1` now traps with
  `Tk runtime error: integer overflow` and exits 1 instead of
  printing 2147483648. Regression coverage: tests/narrow_ints.tk
  (boundary values) and `make trap-test` (trap cases in every
  backend). Honest limits: array elements, enum payloads and match
  bindings are untyped 64-bit slots and are not narrow-checked yet;
  general i64 arithmetic overflow traps on x86-64/C, not ARM64 yet.
- Examples and stdlib canonicalised to `ret`. `return` remains a
  supported legacy alias because the compiler and tests still use it.
- Honest release state: this pack is prepared locally by
  tools/release.sh. The binaries are not in git (release/ in git has
  only these notes and SHA256SUMS.txt) and publishing a GitHub
  Release is a manual step (docs/RELEASING.md). Until then, build
  from source: `make` (C bootstrap 0.7.0, old `-o out.tke` syntax),
  then `make bootstrap` (Tk driver 0.9.165, positional output).
- docs/INDEX.md separates current docs from design notes and the
  historical archive.

Suites: `make test` 71 PASS, `make test-native` 77 PASS,
`tk suite` 78 PASS, `make trap-test` PASS, ARM64 emulator tests
37 PASS, Tk fuzz 70 PASS, fuzz differential 60 programs agree
(native/interpreter/ARM64). Bootstrap stage1 == stage2
byte-identical.

Also included: type checker stage 6 (all 24 invalid test files
rejected), script mode with library imports, stdlib
math/json/csv/collections/random/time/text/canvas/framebuffer/http/
tensor/bitops/bytecell/u128/utf8_stream, tutorials, TkForge editor
support, ARM64 stage 5, Android PIE stage 2, ARM64 Mach-O stage 1,
local package registry, debugger trace, terminal canvas and
framebuffer, HTTP over Linux sockets (curl-tested) and Windows
Winsock stage 1, integer and f64 tensor matmul.

Token bench: 538 tokens vs Python 654, Go 906, Rust 864 on 9 realistic
programs under tiktoken cl100k_base (bench/tokens/; Go/Rust counted,
not compiled on the test machine).

Files: tk-linux, tk-windows.exe, tk-mac.mac, SHA256SUMS.txt
Usage: tk build hello.tk [output] ; tk run hello.tk ;
tk check hello.tk ; tk --help ; tk doctor

Honest limits: Windows programs run on the developer laptop, but a
clean build on Windows still awaits final laptop verification, and
the Winsock server is import-table verified only. The macOS binary
is unverified on a Mac. ARM64 output is emulator-differential
verified, not run on ARM hardware. The type checker is not full
inference yet. Research preview, not production.

GPL-3.0, Copyright (C) 2026 elvasi
