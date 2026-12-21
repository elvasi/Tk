# Tk Bootstrap Exit Plan

The compiler currently shipped as `src/tk.c` is a C11 bootstrap. Native `.tke`
files are generated through a temporary C backend and host C compiler. This is
legacy infrastructure, not the intended Tk implementation language.

## Temporary boundary

The bootstrap may remain as a reference compiler and test oracle while Tk gains
arrays, strings/bytes, maps, file access, modules, and compiler data structures.
It must not be described as self-hosting. New public libraries should be
implemented in `.tk`; any temporary host primitive must be explicitly labelled
as bootstrap-provided and have a replacement plan.

## Exit sequence

- Gate A: specify and test strings, bytes, arrays, maps, errors and ownership.
- Gate B: implement those facilities in Tk source/runtime with matching
  interpreter and native semantics.
- Gate C: implement file APIs and deterministic module resolution.
- Gate D: implement lexer and parser in Tk; run shared conformance tests.
- Gate E: implement semantic analysis, typed IR and diagnostics in Tk.
- Gate F: produce a compiler executable from Tk compiler source.
- Gate G: compile the compiler with itself and compare outputs/reproducibility.
- Gate H: remove the C bootstrap from the normal user build path only after
  supported targets pass the same release suite.

Do not remove the bootstrap early: it remains a useful independent oracle until
self-hosting is reproducible and the supported language subset is equivalent.

