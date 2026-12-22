# Tk v0.9.164 research preview

Self-hosting Tk compiler: bootstrap byte-identical (stage1 == stage2).
15,782 Tk lines in 165 files, 96.1% of Tk+C lines; compiler 9,543 Tk
lines; C bootstrap 646 lines for the first build and reference only.
40 examples, 14 stdlib modules, 30 docs.

New in v0.9.164: type checker stage 6. `tk check` now rejects all 24
invalid test files: break/continue outside loops, assignment to
immutable `let`/`const` values, duplicate parameters, struct fields,
enum variants and types, wrong call argument count and literal
argument types (including `fs`/`str`/`net` builtins), void functions
used as values, float remainder, array equality, incomplete or
unknown struct literal fields, unknown struct field access, unknown
enum variants and payload arity, non-exhaustive match on a known
enum, unknown declared types, and missing or cyclic modules.
`tk suite` is 74 PASS, 0 fail; `make test` 70 PASS and
`make test-native` 76 PASS.

Also included: script mode with library imports (top-level code,
indentation blocks, bare assignment, elif, untyped functions), stdlib
json/collections/random/time/text/math, tutorials,
TkForge editor support, ARM64 stage 5, Android PIE stage 2, ARM64
Mach-O stage 1, local package registry, debugger trace, terminal
canvas and framebuffer, HTTP over Linux sockets (curl-tested) and
Windows Winsock stage 1, integer and f64 tensor matmul.

Token bench: 538 tokens vs Python 654, Go 906, Rust 864 on 9 realistic
programs under tiktoken cl100k_base (bench/tokens/; Go/Rust counted,
not compiled on the test machine).

Files: tk-linux, tk-windows.exe, tk-mac.mac, SHA256SUMS.txt
Usage: tk build hello.tk -> hello.tke ; tk run hello.tk ;
tk check hello.tk ; tk --help ; tk doctor

Honest limits: Windows programs run on the developer laptop, but a
clean build on Windows still awaits final laptop verification, and
the Winsock server is import-table verified only. The macOS binary
is unverified on a Mac. ARM64 output is emulator-differential
verified, not run on ARM hardware. The type checker is not full
inference yet. Research preview, not production.

GPL-3.0, Copyright (C) 2026 elvasi
