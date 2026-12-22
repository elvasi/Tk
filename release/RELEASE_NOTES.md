# Tk v0.9.162 research preview
Self-hosting Tk compiler: bootstrap byte-identical, self-compile ~1s, hello compile 0.003s.
New: tk doctor/pkg init/fmt/test/interp; TkForge diagnostics from tk check; OS boot stage 2 loader; honest token bench (292 vs 214, claim unproven). Binaries refreshed 2026-12-22.
Files: tk-linux, tk-windows.exe, tk-mac.mac (Mac unverified), SHA256SUMS.txt
Usage: tk build hello.tk -> hello.tke ; tk run hello.tk ; tk --help
Windows clean build still awaiting laptop verification.
GPL-3.0, Copyright (C) 2026 elvasi
