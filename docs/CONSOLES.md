# Consoles — stage 2 engine-route prototype (Xbox, PlayStation, Nintendo)

Tk's vision includes Xbox, PlayStation and Nintendo. This document
is the honest route, not a claim: **no console target exists yet**,
and none can be verified on this machine. Stage 2 below prototypes
the engine route on PC only.

## Why consoles are different

Linux, Windows and macOS let anyone compile and run a binary.
Consoles are closed platforms:

- **Dev kits and SDKs are gated.** Microsoft, Sony and Nintendo
  approve developers, then provide hardware and SDKs under NDA.
  The public cannot download a PlayStation or Switch SDK.
- **Binaries are signed and packaged** in platform formats, checked
  by the console firmware. An unsigned ELF/PE/Mach-O will not run.
- **APIs are platform-specific**: graphics (DirectX on Xbox, GNM on
  PlayStation, NVN on Nintendo), input, audio, save data, trophies/
  achievements, networking and store services all differ.
- **Certification** is required before publishing, with platform
  rules on behaviour, performance and online features.

Official native development on all three is C/C++ based. C# reaches
consoles through Unity; Unreal uses C++/Blueprint. Rust, Go and
Python have no official native console route today.

## What Tk already has that helps

- Native codegen with no linker/assembler dependence: x86-64
  (Linux ELF, Windows PE, macOS Mach-O) and ARM64 (Linux ELF,
  Android PIE stage 3, ARM64 Mach-O stage 2 shape). Xbox Series and PlayStation 5
  are x86-64; Nintendo Switch is ARM64 — the two instruction sets
  Tk already emits.
- A tiny runtime with no garbage collector, predictable memory
  (arena), and traps instead of silent corruption.
- Script mode and a small compiler that could run on a dev kit.

## Staged route

1. **Stage 1:** design only (this document's route).
2. **Stage 2 — engine route prototype, done on PC:**
   `examples/console_game.tk` is game logic with no platform
   calls: a pad bitmask per frame in, an RGB framebuffer out
   (`stdlib/framebuffer.tk`), scripted pad sequence standing in
   for a controller. Verified three ways with identical output
   (player 6,6, score 20, same framebuffer checksum): Tk native
   build, Tk interpreter, and generated C compiled by `cc` — the
   generated-C path is what a platform SDK would compile. It is
   in `tk suite`. This proves the game-logic shape, not a console
   run: no SDK, graphics/input/audio bindings, packaging or
   signing exist.
3. **Stage 3 — approved developer:** apply to ID@Xbox, PlayStation
   Partners and Nintendo's developer programme with a working game
   or engine demo. Approval is the platform holder's decision.
4. **Stage 4 — native backend per platform:** codegen plus SDK
   bindings (graphics/input/audio) behind Tk modules, packaging
   and signing through the official tools, certification.

## Honest limits

- No dev kit, SDK, console hardware or platform approval exists
  for Tk today.
- Graphics is a software framebuffer only; real input/audio
  modules do not exist in Tk yet on any platform. The stage 2
  prototype takes a pad bitmask and returns pixels precisely so
  a platform layer can supply both later.
- Timelines depend on platform holders, not only on Tk work.

Until stage 3, the correct colour for consoles stays red:
direction recorded, PC prototype only, lots of work, external
gates.
