# Tk history

Full history lives in git and in the per-checkpoint changelogs. This file is
only a short index so old notes do not contradict the present.

- v0.9.104 — GPL-3.0, logo, first public GitHub checkpoint.
- v0.9.105–v0.9.106 — crash/overflow/escape/BOM fixes, compact spellings.
- v0.9.107 — native integer arrays.
- v0.9.108 — text file I/O.
- v0.9.109–v0.9.110 — Tk-written whole-file scanner, keyword/type classes.
- v0.9.111 — sanitizer/fuzz/differential audit fixes.
- v0.9.112 — `for` loops, stale-doc cleanup.
- v0.9.113 — scanner line/column diagnostics.
- v0.9.114 — module loading.
- v0.9.115 — structs, enums, match.
- v0.9.116 — Tk-written parser.
- v0.9.117 — everyday tools: str.*, const, field-index assignment, fewer reserved words.
- v0.9.118 — Tk parser retains AST nodes.
- v0.9.119 — AST parent/child links in Tk parser.
- v0.9.120 — Tk-written type checker (first stage).
- v0.9.121 — type checker stage 2: scopes and calls.
- v0.9.122 — type checker stage 3: literal types.
- v0.9.123 — type checker stage 4: expression types.
- v0.9.124 — Tk-written interpreter, first stage.
- v0.9.125 — Tk-written code generator, first stage.
- v0.9.126 — byte I/O and Tk-written ELF writer.
- v0.9.127 — Tk source to ELF executable, no external tools.
- v0.9.128 — user functions in native codegen.
- v0.9.129 — strings in native codegen.
- v0.9.130 — arrays in native codegen.
- v0.9.131 — structs/enums/match in native codegen.
- v0.9.132 — file I/O in native codegen.
- v0.9.133 — modules, str tools, const, concat in native codegen.
- v0.9.134 bootstrap: Tk compiles Tk, stage1 == stage2 byte-identical
- v0.9.135 argc/argv in all backends, driver takes real arguments
- v0.9.136 env/input in all backends
- v0.9.137 driver build/check/--version commands, docs reconciled
- v0.9.138 Windows PE32+ writer in Tk with kernel32 imports
- v0.9.139 Windows runtime routines, driver .exe output
- v0.9.140 compiler speed: bootstrap 75s -> 44s
- v0.9.141 native bounds checks, warnings fixed, fuzz clean
- v0.9.142 native div/string traps, short-circuit &&/||
- v0.9.143 imm64 literals, overflow traps, INT_MIN print
- v0.9.144 Windows fs/argv/env/input routines
- v0.9.145 driver run/tokens/ast, release script
- v0.9.146 first benchmark proof (runtime + tokens)
- v0.9.147 opt/res values
- v0.9.148 generic functions stage 1
- v0.9.149 keywords in Tk driver
- v0.9.150 Mach-O writer + mac target stage 1
