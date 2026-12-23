# Tk keyword registry

Tk registers exactly 100 words. The registry is defined in Tk
(`tools/gen_keywords.tk`) and generated into `src/keywords.h`; run
`tk keywords` (Tk driver) or `./build/tk keywords` (C bootstrap)
for the live list.

Active today (syntax exists, cannot be used as a name): `fn`, `let`,
`var`, `if`, `else`, `while`, `return`, `use`, `true`, `false`,
`for`, `in`, `break`, `continue`, `match`, `some`, `none`, `err`,
`struct`, `enum`, `const`. Compact active spellings outside the
registry: `els`, `whl`, `ret`, `brk`, `cnt`, `stc`, `enm`, `mtc`,
`typ`, `as`, `bol`, `v0d`. The compact forms are canonical:
examples and stdlib write `ret`, not `return`. The long forms
remain supported legacy aliases because the compiler source and
tests still use them; they are not removed, and new code should
not use them.

Everything else in the registry is contextual: reserved for
future syntax, but usable as an ordinary name today (`stack`,
`target`, `test`, `lock`, `channel`, `module`, `type`, ...), as a
variable, parameter, function name, struct field or match
binding. `step` is contextual too: it is only special after a
`for` range, so `var step:i32=2` and `for i in 0..6 step step`
both work. When future syntax claims a contextual word, that
will be a breaking change for code using it as a name in the
claimed position; the registry exists so that day is planned,
not a surprise. See `tests/contextual_names.tk` and
`examples/contextual_names.tk`.
