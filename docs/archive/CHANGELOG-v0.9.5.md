# Tk v0.9.5 — Tk Front-End Tables

## Added

- `compiler/front_end_tables.tk`: a Tk-written, executable front-end table component.
- Stable table IDs for the ten currently recognized keywords, sixteen operator spellings, and seven punctuation spellings.
- Unknown keyword/operator/punctuation checks.
- Interpreter and native `.tke` tests for the new component.
- Explicit no-new-language-dependency policy for this milestone.

## Important limits

- This is not a lexer: it classifies complete spelling strings supplied to its functions.
- It is not a parser, AST, type checker, or complete compiler.
- It does not generate Windows PE files independently.
- The current `src/tk.c` bootstrap and GCC-based backend remain unchanged and are still required by the existing build.
- No PowerShell, batch, C, C++, Rust, Python, or other-language implementation was added to the Tk project. The existing Makefile remains for compatibility with the current bootstrap workflow.
- Direct Windows execution without MSYS2 is not delivered in this release. It requires the Tk-written compiler/runtime and native code generator to become self-hosting first.

## Verification

The new Tk source component was executed with the existing bootstrap in the release build environment. The full regression and native suites must also be verified by the user on Windows.
