# Tk v1.0 Core Feature Design Targets

This document records the next language requirements. It does not claim that the current bootstrap accepts these constructs.

## Composite data

- `arr<T>` is an owning, growable contiguous collection; `slice<T>` is a non-owning view with pointer/length semantics and checked bounds.
- `struct` stores named fields in declaration order with deterministic layout and explicit padding/alignment rules.
- `enum` is a tagged union. The discriminant is always validated before payload access.
- Indexing is checked by default. An explicitly unsafe operation may be introduced only in `system`/`bare` modes.

## Iteration

- `for item in collection` iterates a collection; `for i in start..end` is half-open; `..=` is inclusive.
- `break` exits the innermost loop; `continue` advances the innermost loop.
- `while` and `for` conditions are evaluated with defined short-circuit semantics.

## Errors

- `Option<T>` is `None | Some(T)`.
- `Result<T,E>` is `Ok(T) | Err(E)`.
- No implicit swallowing of errors. Propagation and matching must be explicit.
- Arithmetic traps (division by zero, overflow in checked mode, invalid conversion) produce structured errors.

## Memory

- Default application allocations use a per-task/per-module region allocator for bulk release.
- Dynamic arrays use explicit capacity and length, geometric growth, and failure-atomic reserve.
- Slices borrow storage and cannot outlive the owning region under checked compilation.
- `system`/`bare` modes may expose explicit allocators and unsafe pointer operations.
- The current Tk compiler cannot yet reserve heap memory from Tk; `compiler/arena_model.tk` verifies alignment/capacity arithmetic only.

## Strings and bytes

- `str` is immutable, valid UTF-8. `len` reports bytes; `chars` reports Unicode scalar count.
- `bytes` is arbitrary binary data and never implicitly converts to text.
- Slicing uses half-open byte ranges and validates UTF-8 boundaries. Concatenation and formatting return owned strings.

## I/O and capabilities

- Standard streams, filesystem access, environment reads, clocks, process execution and FFI are explicit APIs.
- External effects require capabilities. Read and write permissions are separate; process and FFI access are separately granted.
- `compiler/capability_model.tk` defines the permission categories; it does not implement host calls.

## FFI

- FFI declarations describe ABI, calling convention, symbol name, parameter types and ownership rules.
- FFI is disabled by default and requires an explicit capability. Safe wrappers should isolate unsafe ABI details.

## Compiler/tooling

- The target pipeline is source -> lexer -> token storage -> parser -> AST -> semantic/type checking -> IR -> optimization -> native codegen.
- The grammar in `spec/TK-1.0.ebnf` is a proposed target grammar. The current bootstrap accepts only the smaller subset in `docs/GRAMMAR.md`.
- Diagnostics use stable codes and source spans. Formatter output must be deterministic and idempotent.
- Constant folding and dead-code elimination precede register allocation. Register allocation belongs after a stable low-level IR exists.

## Bootstrap boundary

All new language models and tests in this milestone are Tk source. The existing C bootstrap and C/GCC native backend remain legacy temporary tools. They were not expanded in this milestone. No new syntax or runtime capability is claimed as implemented until it is integrated into the active compiler and tested end-to-end.

