# Tk keyword registry

Tk reserves exactly 100 words. The registry is defined in Tk
(`tools/gen_keywords.tk`) and generated into `src/keywords.h`; run
`./build/tk keywords` for the live list. Reserved does not mean implemented.

Active today: `fn`, `let`, `var`, `if`, `else`, `while`, `return`, `use` (module file import), `true`, `false`, `for`, `in`.
Compact active spellings outside the registry: `els`, `whl`, `ret`, `brk`,
`cnt`, `bol`, `v0d`. The compact forms are canonical: examples and
stdlib write `ret`, not `return`. The long forms remain supported
legacy aliases because the compiler source and tests still use them;
they are not removed, and new code should not use them.

Everything else in the registry is reserved for future syntax and cannot be
used as an identifier.

