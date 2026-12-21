# Tk self-hosting progress

## Verified in v0.9.9
- Tk-written ASCII byte classifier.
- Tk-written incremental lexer state machine.
- Tk-written byte-at-a-time stream feed.
- Tk-written token emission classification and delimiter reprocessing signal.
- Tk-written offset, line and column cursor primitives.
- Tk-written token length and EOF-state helpers.

## Still required
1. Indexed strings or byte buffers.
2. Dynamic arrays or another safe growable token store.
3. File read API implemented in Tk.
4. Whole-file lexer producing token records.
5. Tk-written parser and diagnostics.
6. Tk-owned typed IR and optimizer.
7. Tk native code generator and linker integration.
8. Tk compiler compiling itself and passing bootstrap-equivalence tests.

## Dependency status
The current compiler and native backend still depend on the legacy C bootstrap and
GCC. The C source was not modified in v0.9.9. The goal remains to remove these
dependencies after a complete Tk-written compiler exists.


## v0.9.10 application validation
- Added and executed a nontrivial Tk terminal calendar using functions, typed values, conditionals, loops, arithmetic, modulo and console output.
- Calendar logic passes interpreter and native executable regression tests.
- This validates a small application workload, not GUI support, input handling, persistence, modules or self-hosting.


## v0.9.11 compact token storage format
- Added `compiler/token_layout.tk`, a Tk-written token descriptor with stable token-kind IDs, four flag bits, a 23-bit byte length and a separate 32-bit source offset.
- The descriptor and offset form a fixed 8-byte logical record. The implementation uses arithmetic packing and requires no bitwise operators.
- Added bounds checks for descriptor fields, source spans and storage-size calculations, including overflow rejection.
- Interpreter and native `.tke` tests pass in the development environment.
- This is a tested representation contract, not yet an allocated token array: Tk still lacks dynamic storage, indexed source buffers and file reading. No measured RAM reduction is claimed yet.


## v0.9.13 update

A Tk-written operator model now defines stable IDs and longest-match behavior for the current operator set. It is independently executable and regression-tested, but cannot yet be imported into the lexer because the language has no working module loader. The next compiler gate is still indexed source storage plus real module loading, followed by a whole-file Tk lexer.

## v0.9.99 update — first Tk-owned x86-64 instruction encoder

Added `compiler/win64_codegen.tk`. This executable Tk module emits six machine-code bytes for `mov eax, imm32; ret`, packed little-endian into an i64, and validates zero, 42, INT32_MAX and byte bounds. It is included in `make test` and `make test-native`.

This does not remove the bootstrap. The active parser/type checker remain in `src/tk.c`; `tk build` still emits C and invokes `cc`; there is no PE/COFF writer, general AST lowering, register allocator, or Tk-native source-file writer. Windows physical verification remains pending.


## v0.9.109 update — Tk-written whole-file scanner

Added `compiler/file_scanner.tk`. Unlike the earlier packed-cell and model
components, it reads real files with `fs.read`, scans bytes in Tk, and stores
packed tokens (kind, length, start offset) in a Tk integer array. Its self-test
scans its own source and `examples/hello.tk` with zero error tokens, in both
`make test` and `make test-native`.

Still required before this becomes the compiler lexer: module loading or another
integration path, keyword classification, line/column diagnostics, capacity-aware
array growth (current `push` copies), a Tk-written parser consuming the token
array, and bootstrap-equivalence tests. The active compiler remains the C
bootstrap and `tk build` still emits C and invokes `cc`.


## v0.9.110 update — keyword/type classification

The Tk-written file scanner now separates ordinary identifiers from 111 keyword
spellings (registry plus compact/canonical forms) and 25 type names, using exact
word matching in Tk. Its self-test covers compact spellings and prefix words
such as `letter` / `fnord`, which remain identifiers.
