# Tk v0.8.5 — compact vocabulary

**Status: registry/specification milestone. The v0.7.0 bootstrap does not yet parse these new spellings.**

Tk's official vocabulary is intended to be compact throughout source code, standard-library APIs and tooling. This is not a second language and not a rule that user-defined names must be abbreviated. The registry defines the canonical short spelling of built-in concepts.

## Rules

1. One spelling has one meaning within its namespace.
2. One concept has one canonical spelling; do not keep long and short built-in aliases forever.
3. Prefer 2–4 characters when clear and collision-free. Existing compact forms such as `fn`, `let`, `var`, `i64` and `f64` remain.
4. Keep meaningful consonants. Examples: `tm` = time, `mey` = money, `pw` = power, `plw` = plow.
5. Do not abbreviate user-defined names automatically. `player_health` remains valid if that is clearer.
6. Namespaces separate operation families (`fs.rd`, `net.rd`, etc. may only be introduced if their meanings are formally distinct); a spelling must never silently change meaning.
7. A new entry must pass uniqueness checks before it enters a released registry.
8. Registry entries are versioned and stable. Removing or changing a spelling requires a migration note.
9. Shorter source text does not guarantee fewer model tokens. Measure tokenizer counts on representative models before claiming an AI-efficiency improvement.

## Core examples

| Short | Meaning | Status |
|---|---|---|
| `fn` | function declaration | Existing grammar |
| `let` | immutable binding | Existing grammar |
| `var` | mutable binding | Existing grammar |
| `if` | conditional | Existing grammar |
| `els` | alternative branch | Proposed |
| `whl` | condition loop | Proposed |
| `ret` | return | Proposed; current compiler requires `return` |
| `out` | console output | Existing built-in |
| `tm` | time | Proposed vocabulary term |
| `mey` | money | Proposed vocabulary term |
| `pw` | power | Proposed vocabulary term |
| `plw` | plow | Proposed vocabulary term |

The full initial registry is in `vocab/core.tkv`. CLI spellings are in `vocab/cli.tkv`.

## Compact source example

This example uses only syntax supported by the current v0.7.0 bootstrap; short local names are ordinary identifiers, not newly implemented keywords:

```tk
fn cal_pw(val:f64)->f64 {
    return val*val
}

fn main()->i32 {
    let tm:i32=10
    let mey:i32=500
    let pw:f64=cal_pw(5.0)
    out(tm,mey,pw)
    return 0
}
```

## Registry validation

The release check verifies:

- no duplicate short forms;
- no empty fields;
- no duplicate CLI command forms;
- every entry has exactly one meaning and a status;
- legacy-active spellings are distinguished from proposed spellings.

The current compiler does not yet provide `tk wc`. Validation for this package was performed as a release-build check; the future `tk wc` command is specified, not implemented.

