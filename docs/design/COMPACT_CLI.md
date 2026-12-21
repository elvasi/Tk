# Tk v0.8.5 — compact CLI

**Status: command design only.** The current compiler still accepts the long v0.7.0 commands shown in `README.md`. These short commands are not active until the compiler is rewritten in Tk and the CLI parser is implemented and tested.

## Canonical short commands

| Short form | Meaning |
|---|---|
| `tk v` | version |
| `tk h` | help |
| `tk r main.tk` | run source |
| `tk b main.tk` | build native output |
| `tk c main.tk` | check source |
| `tk t` | run tests |
| `tk d main.tk` | debug |
| `tk f main.tk` | format |
| `tk cl` | clean generated output |
| `tk pf app.tke` | profile |
| `tk pk` | package project |
| `tk n App` | create project |
| `tk ma gfx` | add module |
| `tk mr gfx` | remove module |
| `tk up` | update dependencies |
| `tk a main.tk` | export AST |
| `tk ts main.tk` | show tokens |
| `tk i` | project info |
| `tk doc fs.rd` | API documentation |

## Vocabulary commands

```sh
tk w
tk w pw
tk wa pw power
tk ws mth
tk wc
```

- `w`: list entries, or inspect a short form when one is supplied.
- `wa`: add a mapping; arguments are `short-form` then `meaning`.
- `ws`: search the registry.
- `wc`: validate collisions and malformed entries.

## Compact flags

| Flag | Meaning |
|---|---|
| `-o` | output path |
| `-t` | target |
| `-O` | optimized release build |
| `-g` | debug symbols |
| `-q` | quiet output |
| `-v` | verbose output |

## Compatibility

The command parser must reject ambiguous prefixes instead of guessing. The short form is the canonical CLI; long spellings are not permanent aliases. A migration tool may rewrite old command invocations, but should not silently reinterpret them.

