# Consoles — stage 1 design (Xbox, PlayStation, Nintendo)

Tk's vision includes Xbox, PlayStation and Nintendo. This document
is the honest route, not a claim: **no console target exists yet**,
and none can be verified on this machine.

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
  Android PIE, macOS Mach-O stage 1). Xbox Series and PlayStation 5
  are x86-64; Nintendo Switch is ARM64 — the two instruction sets
  Tk already emits.
- A tiny runtime with no garbage collector, predictable memory
  (arena), and traps instead of silent corruption.
- Script mode and a small compiler that could run on a dev kit.

## Staged route

1. **Stage 1 (this document):** design only. No code, no claim.
2. **Stage 2 — engine route:** Tk as a scripting layer inside a
   Unity/Unreal title, or Tk outputting C that the platform SDK
   compiles. This is how most non-C++ languages reach consoles.
   It needs no dev kit to prototype on PC.
3. **Stage 3 — approved developer:** apply to ID@Xbox, PlayStation
   Partners and Nintendo's developer programme with a working game
   or engine demo. Approval is the platform holder's decision.
4. **Stage 4 — native backend per platform:** codegen plus SDK
   bindings (graphics/input/audio) behind Tk modules, packaging
   and signing through the official tools, certification.

## Honest limits

- No dev kit, SDK, console hardware or platform approval exists
  for Tk today.
- Graphics/input/audio modules do not exist in Tk yet on any
  platform; a console target without them can only print text,
  which consoles do not offer to games.
- Timelines depend on platform holders, not only on Tk work.

Until stage 3, the correct colour for consoles is red: direction
recorded, lots of work, external gates.
