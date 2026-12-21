# Tk v0.9.133 — modules, str tools, const, concat in native codegen

Native codegen now: string concatenation with +, str.slice/find/
contains/starts, top-level const, and module loading via
native_codegen_file(path): use imports resolve relative to the
importing file, load once, imported main() is stripped.

Proof ELF adds: 42 (const LIMIT), "hello tk" (concat), "ell"
(slice), 6 (find), 1 (contains), 1 (starts). Module proof: helper
module + main module compiles to ELF printing 42, imported main
skipped. Same in interpreter and native paths.

Native codegen now covers the active language subset. Next:
bootstrap test — Tk compiles its own compiler stages.
