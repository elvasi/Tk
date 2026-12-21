# Tk Platform Architecture — v0.9.2

Status: architecture and interface direction. This document does not claim that the APIs below are implemented by the current compiler.

## Product goal

Tk is a general-purpose, self-hosting systems and application language with a first-class scripting workflow. It must cover automation, desktop UI, web software, games, databases, networking, AI, embedded devices and operating systems without requiring a second programming language in the final Tk toolchain.

The language should be compact but not cryptic. Short vocabulary is canonical only where it remains unambiguous. Public APIs must have one stable spelling, machine-readable documentation and tested semantics.

## Independence contract

The final compiler, runtime, standard library, package manager, formatter, language server, debugger, UI framework, web framework, AI framework and OS source are written in Tk. Tk programs compile to native targets without a foreign-language runtime.

A bootstrap compiler may temporarily compile the first self-hosted compiler. That bootstrap is a migration artifact, not a permanent dependency. Every bootstrap dependency must have a removal milestone and a test proving the replacement works. The project must not describe itself as self-hosted until a Tk compiler builds a Tk compiler and the result passes a reproducible bootstrap comparison.

Target operating systems and hardware expose ABIs and device interfaces. Calling an OS API or emitting architecture-specific instructions does not mean implementing Tk in another language. The Tk compiler owns executable/object format generation and linking in the final design.

## Language modes

- `script`: top-level, source-order execution for automation and glue.
- `app`: safe managed application code for desktop, web services, games and AI applications.
- `system`: privileged OS services, drivers and low-level runtime components with explicit unsafe boundaries.
- `bare`: freestanding boot, kernel, firmware and embedded targets without a host OS runtime.

All modes share one lexer, parser, type system, module format, diagnostics and standard library contracts. Mode-specific capabilities are checked by the compiler, not by hidden runtime conventions.

## Core language requirements

Before large frameworks, the language needs:

1. UTF-8 strings distinct from arbitrary bytes.
2. Fixed-width signed and unsigned integers, floats, booleans and explicit conversions.
3. Dynamic arrays, slices, tuples, structs, enums and tagged unions.
4. Generic types and functions with compile-time constraints.
5. `option<T>` and `result<T,E>` with explicit propagation.
6. Deterministic ownership/lifetimes for app mode; explicit allocators and pointers in system/bare modes.
7. Pattern matching, iterators, closures and first-class functions.
8. Modules, visibility, package manifests and reproducible dependency resolution.
9. Concurrency primitives with a documented memory model.
10. Structured diagnostics, formatter, tests, debugger and profiler.

No item is implemented merely because its name is reserved. Each feature needs parser, type checker, interpreter/native lowering, diagnostics, documentation and tests.

## Desktop UI

Long-term Tk UI stack:

- retained widget tree and immediate-mode drawing layer;
- windows, views, layout constraints, flex/grid, text, images, vector paths;
- input events, focus, accessibility tree, clipboard, drag/drop and IME;
- GPU-accelerated renderer with CPU fallback;
- themes, DPI scaling, localization and responsive layouts;
- native platform adapters for Windows, Linux and macOS, later mobile targets.

The public API should describe widgets and state, not force developers to call platform-specific APIs for ordinary UI. Advanced native interop remains available through explicit system modules.

## Web stack

Tk should support both frontend and backend development:

- HTTP client/server, TLS, URL parsing, cookies and streaming;
- HTML document and DOM model, CSS-compatible layout/style model, accessibility semantics;
- browser/WASM target for client-side Tk modules where the browser permits it;
- server-side routing, middleware, templates, WebSocket and server-sent events;
- static-site generation and asset bundling;
- database drivers, migrations, connection pools and transactions;
- authentication/session primitives and secure defaults.

A browser does not execute arbitrary native Tk binaries. Browser deployment requires a defined portable target such as WebAssembly plus a Tk runtime/compiler path, or a separately specified browser integration. Do not promise direct `.tke` execution in browsers.

## Graphics, games and media

- 2D and 3D math, transforms, geometry, animation and scene graphs;
- GPU resource model, shaders, compute and synchronization;
- audio input/output, mixing and spatial audio;
- image decode/encode, font shaping and text rendering;
- asset pipeline, package formats, hot reload and profiling;
- physics, collision and input abstractions as libraries, not mandatory language syntax.

The graphics API should be backend-independent, with explicit resource lifetime and deterministic cleanup.

## Data, networking and services

- byte-safe sockets, DNS, HTTP, TLS and async I/O;
- structured serialization (JSON, CBOR and binary formats);
- SQL and key/value interfaces, transactions and migrations;
- process supervision, logging, metrics and tracing;
- capability-based file/network/process permissions;
- secure random generation, cryptographic primitives and safe protocol defaults.

## AI and compute

- tensor types and shape checking;
- CPU kernels and SIMD;
- GPU compute abstraction for supported hardware;
- automatic differentiation and neural-network layers;
- model/tokenizer formats, inference runtime and training utilities;
- data pipelines and agent/tool interfaces.

AI is a library/runtime capability, not a requirement for compiling or running ordinary Tk programs. Offline compilation remains possible.

## Operating system development

Tk system/bare modes must eventually support:

- boot image and linker layout generation;
- CPU startup and architecture intrinsics;
- interrupt/trap handlers and context switching;
- physical/virtual memory managers and allocators;
- scheduler, synchronization and IPC;
- device discovery and driver interfaces;
- filesystem and block storage;
- network stack;
- process isolation, permissions and security boundaries;
- graphics/display, input and audio drivers;
- userland, shell, package manager and desktop environment.

Boot and interrupt entry points may need small architecture-specific instruction sequences. Those sequences must be represented through Tk's own intrinsics/assembly facility and maintained as Tk source, not delegated to another language compiler.

## Native compiler pipeline

`source -> lexer -> parser -> typed IR -> ownership/effect checks -> optimizer -> target codegen -> object writer -> linker -> executable`

The final Tk compiler owns code generation and object/executable formats for its supported targets. The first target should be x86-64 Windows and Linux, followed by ARM64. Other targets are added only with CI and conformance tests.

## Security and stability

- safe bounds checks by default in app mode;
- explicit unsafe blocks for raw memory and privileged operations;
- no implicit string/byte conversions;
- checked arithmetic where overflow can invalidate safety;
- capability checks before file, network, process or device effects;
- dependency lockfiles, hashes and reproducible builds;
- fuzzing for lexer, parser, serializers and protocol parsers;
- ABI/version policy and stable standard-library contracts.

## Release gates

A platform feature is called implemented only when it has a working Tk example, positive and negative tests, documented error behavior, interpreter/native parity where applicable, resource limits, and performance/memory measurements. Platform claims also require a tested target backend.

