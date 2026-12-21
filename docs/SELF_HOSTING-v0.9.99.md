# Tk v0.9.99 — independent compiler groundwork

## Implemented

`compiler/win64_codegen.tk` is executable Tk source that encodes the x86-64 instruction sequence `mov eax, imm32; ret` into six little-endian bytes packed in an `i64`. It validates the encoding for zero, 42, and `INT32_MAX`, rejects negative inputs for this unsigned-immediate encoder, and checks byte-index bounds. The module is included in both interpreter and generated-native test targets.

This is the first Tk-owned machine-instruction encoder in the project. It is not yet a complete backend: it does not lower a general Tk AST, allocate registers, emit calls/branches/data, write an object file, or construct a Windows PE executable.

## Remaining bootstrap blockers

- The active parser and type checker are still in `src/tk.c`.
- `tk build` still generates C and invokes `cc`.
- Tk still lacks indexed mutable storage and a Tk-native source-file reader/writer in the active runtime.
- The current self-host lexer accepts caller-provided packed input of at most seven bytes; it is not a full-file lexer.
- Windows/MSYS2 execution has not been physically verified in this environment.

## Verification

Run `make test` and `make test-native`. The tests verify the instruction bytes in the Tk interpreter and in the current generated-native path. The latter still depends on the legacy C bootstrap and host C compiler; it is not proof of independent Tk execution.

