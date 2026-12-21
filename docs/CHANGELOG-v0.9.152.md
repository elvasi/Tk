# Tk v0.9.152 — Tk interpreter strings

- Tk-written interpreter now handles string literals, string
  variables, concatenation, len(), and out() of strings, in
  addition to integers/booleans/loops/functions.
- Reserved-word field/variable names in interpreter renamed
  (err, step) so the Tk parser accepts its own interpreter.
- Still missing in interpreter: arrays, structs, enums, modules,
  fs/str builtins. C reference interpreter remains for those.
- Bootstrap byte-identical, suites pass.
