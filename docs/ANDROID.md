# Android target — stage 2 (PIE output)

Status: PIE output implemented and emulator-verified; still not an
Android app. No Android SDK, emulator or device is available on the
development machine, so nothing here is verified on Android yet.
This document records the route and the honest blockers.

## What exists today

- ARM64 stage 5 codegen (integer structs and enums/match included) (`compiler/arm64_writer.tk`): integer
  functions with calls/recursion, variables and expressions,
  `if`/`els`, `whl`, `for` ranges, `brk`/`cnt`, `out` for integers
  and strings, exit code.
- `tk build hello.tk hello.arm` writes a static ARM64 Linux ELF
  using raw `write`/`exit` syscalls. Verified by file type,
  disassembly and `tools/arm64_emulate.py` differential tests
  against the native build. Not run on ARM hardware or qemu.
- `tk build hello.tk hello.apie` writes a position-independent
  `ET_DYN` ARM64 ELF (load base 0, PT_LOAD + PT_DYNAMIC with
  DT_NULL, no relocations: all emitted code is PC-relative).
  Emulator differential PASS in `tools/arm64_tests.sh`.

## Why the .arm file does not just run on Android

1. **Packaging.** Android apps ship as signed APK/AAB packages with
   a manifest, resources and native libraries under `lib/arm64-v8a/`.
   A bare ELF executable is not installable.
2. **Loader.** Android native code is normally a position-independent
   shared library (`.so`) loaded by the bionic dynamic linker, or a
   PIE executable for shell use. The current `.arm` output is a
   fixed-address static executable (`ET_EXEC` at 0x400000).
3. **ABI surface.** The kernel syscall numbers match Linux arm64,
   but apps are expected to go through bionic libc; direct syscalls
   can be blocked by SELinux/seccomp policy for app processes, and
   executing files from app-writable storage is restricted.
4. **Entry point.** An app needs an Activity or NativeActivity
   entry, a window/event loop for anything visual, and lifecycle
   handling. A console `main` only fits a shell/Termux-style test.

## Stage plan

1. **ARM64 codegen subset** — done (stage 5 above).
2. **PIE output** — done as `.apie` above: `ET_DYN`, PC-relative
   code, minimal PT_DYNAMIC. Still missing for bionic: PT_INTERP
   naming `/system/bin/linker64` and any DT_NEEDED entries; those
   arrive with the libc step below. Not run under qemu or Android.
3. **libc surface** — call `write`/`exit` through the PLT against
   `libc.so` instead of raw syscalls, so the binary is a normal
   Android native executable for `adb shell` testing.
4. **APK packaging** — manifest + NativeActivity glue in Tk,
   packaged and signed with SDK tools (`aapt2`, `apksigner`) once
   an Android SDK is installed. No SDK is present today.
5. **Device verification** — install on an emulator or a real
   phone, run the examples, record results here. Until then
   Android stays red/orange in the progress colours, not green.

## What is not planned yet

- iOS is a separate route (Mach-O arm64, code signing, App Store
  rules) and is not covered by this document.
- Consoles (Xbox, PlayStation, Nintendo) need official dev kits
  and platform approval; see docs/VISION.md.
