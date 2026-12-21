# Tk keyword registry

Tk reserves exactly 100 words. The registry is defined in Tk
(`tools/gen_keywords.tk`) and generated into `src/keywords.h`; run
`./build/tk keywords` for the live list. Reserved does not mean implemented.

Active today: `fn`, `let`, `var`, `if`, `else`, `while`, `return`, `use`
(warns; module loading not implemented), `true`, `false`, `for`, `in`.
Compact active spellings outside the registry: `els`, `whl`, `ret`, `brk`,
`cnt`, `bol`, `v0d`.

Everything else in the registry is reserved for future syntax and cannot be
used as an identifier.
