# Tk v0.9.163 research preview

Self-hosting Tk compiler: bootstrap byte-identical, self-compile about 0.9s, hello compile 0.003s.
New: script mode (top-level code, indentation blocks, bare assignment, elif, untyped functions), TkForge editor support with diagnostics, interpreter stage 3.
Token bench: 538 tokens vs Python 654, Go 906, Rust 864 on 9 realistic programs under tiktoken cl100k_base (bench/tokens/; Go/Rust counted, not compiled on the test machine).

Files: tk-linux, tk-windows.exe, tk-mac.mac, SHA256SUMS.txt
Usage: tk build hello.tk -> hello.tke ; tk run hello.tk ; tk --help ; tk doctor

Honest limits: Windows programs run on the developer laptop, but a clean build on Windows still awaits final laptop verification. The macOS binary is unverified on a Mac. Research preview, not production.

GPL-3.0, Copyright (C) 2026 elvasi
