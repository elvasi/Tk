# Tk project status

## Delivered in this package

- Canonical vocabulary specification with one official spelling per operation.
- Proposed short return keyword `ret` for new-style source.
- `out` designated as the single console-output built-in; `print` is marked for migration/removal rather than kept as a permanent synonym.
- Consistent naming rules for keywords, types, functions, variables and module namespaces.
- Standard-library naming proposal (`fs`, `mem`, `io`, `gpu`, etc.).
- CPU, RAM, SSD and GPU performance architecture and measurement methodology.
- Staged roadmap and release gates.

## What is not implemented

The compiler shipped in this package is still the v0.7.0 C11 bootstrap. It still accepts the old v0.7 syntax, including `return` and the existing `print` alias. It does not yet accept the proposed v0.8 `ret` syntax, arrays, `for`, structs, enums, generic containers or real module loading. The design documents are not compiler features.

No new runtime, memory allocator, GPU backend, native code generator or performance optimization has been implemented in this design-only milestone. The native backend still generates temporary C and invokes the host C compiler.

## Next implementation gate

The next implementation milestone must move compiler functionality into Tk source as the language gains the necessary features. Until then, changes to the legacy C bootstrap must not be described as Tk-written implementation. A feature is considered implemented only after grammar, semantic rules, execution/code generation, diagnostics and tests are present.

## v0.8.1 Tk-written library slice

- Added `stdlib/math.tk`, containing seven integer utility functions written
  in Tk source: absolute value, min, max, clamp, even, odd and GCD.
- Added `tests/math_stdlib.tk`, checked and executed by the interpreter and
  compiled to a native `.tke` executable.
- The interpreter and native executable both print `Tk stdlib math: PASS`.
- Separate module import/linking is still unavailable; `use` is not yet a
  module loader. The test harness duplicates the library functions for now.
- Compiler remains v0.7.0; no compiler implementation was changed.

## v0.8.2 source milestone

- Expanded the Tk-written integer math library with sign predicates,
  zero/positive/negative predicates, multiple checking and primality testing.
- Added edge-case tests, including a zero divisor and prime/composite values.
- Added a deterministic prime-count native workload (2..10,000 => 1,229).
- Linux verification: `make test`, `make test-native`, and the prime-count
  native workload passed in the build environment.
- This is not a compiler implementation release: bootstrap remains v0.7.0.

## v0.8.3 source milestone

- Added integer floor-square-root and perfect-square helpers in Tk source.
- Added regression coverage for zero, negative, exact and inexact cases.
- The compiler remains v0.7.0; this is a standard-library source update.

## Newly identified semantic issue

- The current interpreter evaluates the right-hand side of `||` even when the
  left-hand side is already true. A square-root edge-case test exposed this
  when a guard expression still evaluated a division by zero. Do not rely on
  short-circuit behavior in the v0.7 bootstrap. Short-circuit `&&`/`||` must
  be specified and tested before the final Tk language treats them as safe
  control-flow operators. The v0.8.3 Tk source avoids guarded division by
  using nested `if` statements.


## v0.8.4 scripting model design

- Added a design for Tk as a general-purpose language with a first-class
  scripting workflow.
- Proposed `#mode script` with top-level, source-order execution; retained
  `main()` for app mode and freestanding entry behavior for system/bare.
- Specified automation/glue APIs, embedding boundaries, capability controls,
  cache behavior, performance measurements and acceptance tests.
- No compiler or runtime implementation changed. The bootstrap remains
  v0.7.0; script mode and all proposed module APIs remain unimplemented.

## v0.8.5 compact vocabulary milestone

- Added `vocab/core.tkv` and `vocab/cli.tkv` as versioned compact registries.
- Added unique forms for common language concepts and tools, including the
  requested `tm`, `mey`, `pw` and `plw` examples.
- Specified compact CLI forms (`v`, `r`, `b`, `c`, `w`, `wa`, `ws`, `wc`, etc.)
  and short flags.
- Added a compact-name Tk example that uses only syntax supported by v0.7.0.
- No compiler code changed. The CLI forms and new keyword forms are design-only;
  the current compiler remains v0.7.0 and uses its existing long commands.
- Future implementation gate: port the compiler/CLI to Tk, then activate the
  compact registry with parser-level collision checks and regression tests.


## v0.9.0 compact registry runtime

- Implemented Tk-written command and vocabulary lookup in `stdlib/compact.tk`.
- Stable v0.9 numeric IDs: 23 CLI forms and 97 vocabulary forms.
- Unknown values map to ID 0; CLI and vocabulary namespaces are separate.
- `tests/compact_registry.tk` checks every mapping and negative cases.
- `make test` and `make test-native` now include the compact registry test.
- Compiler CLI is not yet using these mappings; compiler remains C11 bootstrap
  v0.7.0. Tk still needs file I/O, module loading, process/argument access and
  compiler data structures before the CLI/compiler can be ported fully.

## v0.9.1 core infrastructure specification

- Defined acceptance contracts for UTF-8 strings, byte buffers, dynamic
  arrays, hash maps, capability-checked file APIs, deterministic module
  resolution, and the Tk-written compiler pipeline.
- Added a bootstrap exit plan with explicit self-hosting/reproducibility gates.
- Added benchmark methodology and a `benchmark-core` target for currently
  supported integer-loop and prime-count workloads.
- Allocation, array, map, file-I/O, compiler-front-end and peak-memory
  benchmarks are intentionally not claimed yet: the corresponding runtime
  facilities are not implemented.
- No compiler/runtime code changed. Bootstrap remains v0.7.0 C11 and the
  native backend still uses temporary C generation plus the host compiler.

## v0.9.2 update — Platform foundation

- Added working Tk-written integer geometry helpers in `stdlib/geom.tk`.
- Added `tests/geom_stdlib.tk`; interpreter and native `.tke` tests pass in the release build environment.
- Added `docs/design/PLATFORM_ARCHITECTURE.md` describing the long-term Tk platform across desktop UI, web, graphics, games, data, networking, AI, embedded systems and OS development.
- Added `docs/design/IMPLEMENTATION_RULES.md` making Tk-only feature development and truthful bootstrap status explicit.
- No compiler implementation changes: current compiler remains v0.7.0 C bootstrap and current native backend still invokes C/GCC.

## v0.9.3 performance and safety baseline

- Added deterministic CPU workloads for 10M, 100M and 500M iterations, prime
  counting through 1M, state-dependent branches, function-path execution and
  recursive calls at a bounded depth.
- Added repeatable benchmark targets and report template. The tests verify
  checksums/results so an incorrect or optimized-away workload is less likely
  to be reported as a successful performance improvement.
- Expanded the Tk-written geometry module with a documented bounded input
  domain and rectangle intersection helpers. The maximum absolute input value
  is 1,000,000,000; callers should validate inputs with `geom_valid`.
- Added pure boolean truth-table tests. These do not resolve the known
  short-circuit side-effect bug in the bootstrap evaluator.
- `make test` and `make test-native` pass in the Linux release-build
  environment. Windows/MSYS2 testing is still required.
- The compiler remains C11 bootstrap v0.7.0 and native `.tke` builds still use
  temporary C generation plus the host compiler. No new C implementation was
  added. GPU compute, Tk heap allocation, Tk file I/O, arrays/maps, module
  loading, and self-hosting remain unavailable.

## v0.9.4 performance and self-hosting foundations

- Added same-kernel 50M and 200M CPU workloads with verified checksums to
  bracket the existing 100M and 500M tests.
- Added a minimal startup program and dedicated scaling/startup Make targets.
- Added Windows procedures for high-resolution process startup, live RAM
  sampling and a temporary OS-level SSD scratch test. These are explicitly
  not Tk filesystem or GPU benchmarks.
- Added `compiler/keyword_table.tk`, a Tk-written, self-tested keyword-ID
  component for the ten words in the current bootstrap grammar.
- No compiler C code was changed. The keyword table is a small compiler
  foundation, not a lexer/parser or self-hosted compiler.
- Arrays, maps, file APIs, module loading, heap allocation, GPU compute and
  direct native code generation remain unavailable. Bootstrap is still C11
  v0.7.0 and native builds still use temporary C plus the host compiler.
- Linux release-build checks and benchmark targets passed; Windows/MSYS2
  verification is pending.

## v0.9.5 update

Added the Tk-written `compiler/front_end_tables.tk` component. It classifies the current keyword, operator, and punctuation spellings by stable IDs and tests unknown spellings. This is a front-end table, not a lexer or self-hosted compiler. The C11 bootstrap and GCC backend remain legacy dependencies; direct Windows-only execution is not yet available.


## v0.9.6 — TKS native status format foundation

- Added `project/status.tks`, an executable Tk-source status report with
  conservative states for lexer, parser, type checker, code generation,
  self-hosting, UI, web, OS and AI subsystems.
- Added `compiler/status_format.tk`, a Tk-written status registry with seven
  stable state IDs and unknown-state rejection.
- Added `tests/status_format.tk` and interpreter/native test targets.
- TKS v1 is a genuine Tk program using a `.tks` extension, but it is not yet a
  standalone declarative data format: the legacy parser handles its contents.
- No C implementation was added or modified. The C11 bootstrap and GCC backend
  remain dependencies.

## v0.9.7 — Tk-written token model

- Added `compiler/token_model.tk` with nine stable token-kind IDs.
- Added exact-lexeme classification for the 10 keyword, 16 operator and 7 punctuation spellings currently registered (33 total).
- Added interpreter and native `.tke` tests for known and unknown lexemes and token-kind IDs.
- Expanded `project/status.tks` to report 13 subsystems, distinguishing the token model from the not-yet-implemented source lexer.
- `make test` and `make test-native` passed in the Linux build environment.
- This is not a scanner: it cannot split arbitrary source text, classify numeric/string literals, skip comments or track source positions. It does not change the compiler implementation.
- The C11 bootstrap and C/GCC native backend remain legacy dependencies. No new C feature implementation was added.

## v0.9.8 — Tk-written lexer core foundation

- Added `compiler/lexer_core.tk`: ASCII byte classification and an incremental
  finite-state machine for identifiers, integer/fraction literals, strings,
  escapes, line comments, block comments and operator runs.
- Added token-state classification and an explicit delimiter reprocessing rule.
- Added `tests/lexer_core.tk` and interpreter/native test targets.
- This is not yet a whole-file lexer: indexed strings, byte buffers, file I/O,
  dynamic token storage and source-position tracking are still missing.
- UTF-8 identifiers, exponent numeric literals and longest-match operator
  validation are not implemented.
- No C implementation was added or changed. The legacy C11 bootstrap and
  temporary-C/GCC native backend remain dependencies.

See `docs/STATUS-v0.9.8.md` for the release-specific subsystem table.


## v0.9.9 — incremental byte-stream lexer

- Added `compiler/lexer_stream.tk` with byte-at-a-time state feeding, token
  emission classification, delimiter reprocessing, token-length tracking,
  EOF classification and source cursor offset/line/column functions.
- Added CR, LF and CRLF cursor tests and regression coverage.
- `make test` and `make test-native` passed in the Linux build environment.
- Whole-file scanning remains unavailable because indexed strings, byte
  buffers, dynamic token arrays and file reading are not yet implemented.
- Parser, type checker, IR, runtime, native code generation and self-hosting
  remain legacy or missing as recorded in `project/status.tks`.
- No new C implementation was added; the legacy C11 bootstrap and GCC backend
  remain temporary dependencies.


## v0.9.10 — Tk Calendar application

- Added `examples/calendar.tk`, a working terminal calendar written entirely in Tk source.
- Implements Gregorian leap-year rules, month lengths, weekday calculation and a seven-column monthly renderer.
- Embedded date regressions cover leap years 2024, 2023, 1900 and 2000; February lengths; month lengths; and known weekdays.
- `make test` runs the calendar in the interpreter; `make test-native` builds and runs `build/calendar.tke`.
- Verified in the Linux build environment: parser/type-check, interpreter output, native `.tke` output, full `make test`, and full `make test-native` all pass. Windows/MSYS2 verification remains pending.
- The calendar is terminal-based. Tk does not yet have general input, date/time, file persistence, module loading or a general UI/window framework. The displayed year/month are constants near the start of `main()`.
- No compiler C source was changed. The temporary C11 bootstrap and C/GCC native backend remain legacy dependencies; this release adds application logic only in `.tk` source.


## v0.9.11 — Compact token layout foundation

- Added `compiler/token_layout.tk`, a Tk-written compact token descriptor format.
- Each logical token record uses 8 bytes: a packed 32-bit descriptor (4-bit kind, 4-bit flags, 23-bit byte length) plus a separate 32-bit source offset.
- Added validation for field ranges, source spans, and token-storage size overflow.
- Interpreter and native `.tke` tests pass in the development environment.
- This defines a compact format but does not yet allocate or store token arrays. Actual memory savings must be measured after dynamic arrays and whole-file scanning exist.
- No C source was changed and no new C feature was added. The legacy C11 bootstrap and C/GCC native backend remain temporary dependencies.


## v0.9.13 — Tk-written operator model

- Added `compiler/operator_model.tk` with 16 stable operator IDs.
- Added explicit longest-match recognition for `==`, `!=`, `<=`, `>=`, `&&`, `||` and `->`.
- Unmatched second bytes are left for reprocessing as the next token; comment openers `//` and `/*` are identified separately so comments take priority over `/`.
- Added interpreter and native `.tke` regression programs and integrated them into `make test` and `make test-native`.
- This is a standalone Tk-written compiler component. It is not yet linked into the active bootstrap lexer because Tk module loading and a Tk-owned whole-file scanner are not implemented.
- No C source or new non-Tk feature implementation was added. The existing C11 bootstrap and C/GCC native backend remain temporary legacy dependencies.

## v0.9.15 — expression parser control model

- Added `compiler/parser_model.tk`, a Tk-written Pratt/precedence-climbing decision layer.
- Added prefix/atom classification, infix binding-power decisions, associativity-aware RHS minimum precedence, terminator checks and parenthesis-close checks.
- Added standalone regression tests and interpreter/native Make targets.
- Full `make test` and `make test-native` passed in the Linux development environment.
- This is not a complete parser: no source/token cursor, token-array storage or AST construction is implemented. The active parser remains legacy.
- No C source was changed; the existing C bootstrap and GCC backend remain temporary legacy dependencies.


## v0.9.16 — Tk-written AST descriptor foundation

- Added `compiler/ast_model.tk`, a compact 64-bit AST node descriptor model.
- Four 15-bit fields encode node kind, operator ID, left/payload reference and right-child reference; this is 8 bytes per logical descriptor.
- Added checked pack/decode operations, node-ID bounds, node-shape validators for leaves/unary/binary/call nodes, and sequence-bound checks.
- Added `tests/ast_model.tk` and integrated interpreter/native test targets.
- The descriptor is a representation model only. There is still no dynamic AST allocation, token-array storage, source reader, token-consuming parser or active-parser integration.
- No C source was changed. The legacy C11 bootstrap and C/GCC native backend remain temporary.

## v0.9.21–v0.9.25 checkpoint

Added Tk-written, independently executable models for composite type descriptors, loop-control transitions, Option/Result tagged values, region allocator arithmetic, system capability categories, structured diagnostics and deterministic formatter rules. Added proposed Tk 1.0 EBNF in `spec/TK-1.0.ebnf` and design contracts in `docs/design/CORE_FEATURES-v1.0.md`.

These are foundations, not integrated language features. The current bootstrap still does not support arrays/slices/structs/enums, for/break/continue, Option/Result syntax, actual heap allocation, string slicing/UTF-8 APIs, filesystem/process/clock/FFI host calls, source rewriting formatter, or the proposed grammar. The C bootstrap and C/GCC backend remain legacy temporary components and were not modified for these features.

## v0.9.26 — Canonical type layout foundation

Added pure-Tk `compiler/type_layout.tk` and `tests/type_layout.tk`. The model
verifies stable TypeKind IDs, 16-byte TypeDesc and 12-byte FieldLayout schemas,
checked `align_up`, fixed-array size/alignment/stride, 16-byte slices, sequential
struct field placement, explicit alignment, zero-sized layouts, enum tag widths
and aligned payload layout. Interpreter tests pass in the current Linux build.
Native `.tke` and full regression verification are tracked separately in the
release test results. This remains a semantic layout model: active parser,
typechecker, dynamic type table, runtime composite storage and native composite
lowering are not implemented. No C source was changed.

## v0.9.27–v0.9.30 checkpoint

Added type-registry allocation/interner contracts, the canonical 13-type
primitive catalog, index/field AST descriptor kinds and validation, postfix
expression decision rules, and fixed-array/index semantic models. The Tk 1.0
EBNF now uses `[T; N]` for fixed arrays and `[]T` for slices. All additions are
Tk-written models with interpreter/native regression coverage. Dynamic type
registry storage, active parser/typechecker integration and composite runtime
lowering remain unimplemented because the current Tk language lacks dynamic
mutable indexed storage. Linux x86-64 `make test` and `make test-native` pass;
Windows/MSYS2 verification is pending.
