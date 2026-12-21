# Tk scripting model (design proposal)

## Decision

Tk should support scripting as a first-class way to use the language, while
remaining a general-purpose compiled language. “Scripting” describes a style
of use and execution workflow; it does not require Tk to be interpreted only.
A Tk script may be interpreted initially, cached as bytecode, JIT-compiled, or
compiled ahead of time to a native `.tke` executable.

This follows the supplied scripting-language reference: scripts commonly
automate tasks, glue components together, start at the top of a file, and may
be embedded in host applications. The reference also notes that scripting
languages can grow from small automation tools into portable general-purpose
languages.

## Four execution modes

| Mode | Purpose | Entry behavior | Runtime expectation |
|---|---|---|---|
| `script` | Automation, command-line tasks, quick tools, glue code | Execute top-level statements in source order | Small runtime; interpreter first, optional bytecode/JIT/native later |
| `app` | Desktop apps, games, services, AI applications | Start at `fn main()` | Standard application runtime |
| `system` | OS services, drivers, low-level components | Explicit entry point | Controlled memory and OS interfaces |
| `bare` | Boot, kernels, firmware, embedded targets | Target-defined entry point | Freestanding; no host OS runtime |

`script` is additive. It must not change the meaning of existing `app`,
`system`, or `bare` programs.

## Proposed script syntax

The following is a target example, **not accepted by the v0.7 bootstrap**:

```tk
#tk 0.9
#mode script

let src = "input.txt"
let dst = "output.txt"

let data = fs.read(src)
fs.write(dst, text.upper(data))
out("Processed", src, "->", dst)
```

A script starts executing at its first executable top-level statement. Function
and type declarations define reusable symbols; they do not execute as ordinary
statements. Imports are resolved before execution. Top-level statements run in
source order. Errors stop the script by default and report the source location.

A script may also define functions and call them from top-level code:

```tk
#mode script

fn twice(x:i64)->i64 {
    ret x*2
}

out(twice(21))
```

The `ret` spelling belongs to the proposed new syntax. The current bootstrap
still requires `return`.

## Script and application are two workflows, not two languages

- Same lexer, parser, types, standard library, diagnostics and module system.
- Same `.tk` source extension.
- No separate scripting-only syntax for arithmetic or data structures.
- A script can grow into a multi-file project and later become an application.
- A script can be packaged as `.tke`; script mode does not imply permanent
  interpretation or a performance penalty.
- `tk run file.tk` should favor fast edit-run iteration.
- `tk build file.tk -o file.tke` should produce a native executable when the
  selected target supports it.

## Proposed command behavior

```text
tk run task.tk                 # run script or app
 tk check task.tk              # parse and type-check without running
 tk build task.tk -o task.tke  # build native executable
 tk run task.tk -- arg1 arg2   # pass arguments to script
```

The leading spaces above are illustrative only; actual CLI formatting should
not include them. The compiler must distinguish script mode from app mode and
produce a clear error if an app has no valid `main` entry point.

## Automation and glue interfaces

The standard library should provide consistent modules rather than duplicate
commands:

- `fs`: filesystem operations
- `proc`: process execution and exit status
- `env`: environment variables and arguments
- `path`: path joining and normalization
- `text`: string and text processing
- `net`: network operations
- `ui`: supported GUI/application automation interfaces

These are proposed module names, not implemented modules. Each operation has
one canonical name. Avoid permanent synonyms such as `out`, `print`, `echo`,
and `write` all meaning console output. Keep `out` as the proposed canonical
console output operation; `fs.write` means writing a file and is a distinct
operation.

External effects must be explicit and permission-controlled. For example,
process execution, network access, and writing outside the project directory
must be visible in the program's declared capabilities or runtime policy.
GUI automation should use supported accessibility/UI APIs where possible,
not assume that pixel-based clicking works reliably on every system.

## Embedding

A later Tk runtime should be embeddable in a host application through a stable
Tk API. Hosts should be able to:

1. create and destroy an isolated Tk runtime;
2. load a script or compiled module;
3. provide host functions/objects through an explicit interface;
4. pass values and receive results;
5. set execution limits and capabilities;
6. stop execution and retrieve structured diagnostics.

Embedding is a runtime/API milestone. It is not achieved merely by adding an
`embed` keyword.

## Performance requirements

Scripting convenience must not force a large always-resident runtime:

- Keep the base script runtime small and lazily load optional modules.
- Cache parsed/typed bytecode by source hash and compiler version.
- Avoid repeatedly parsing unchanged imported modules.
- Use bounded caches with an explicit clear command.
- Release temporary values deterministically where possible.
- Provide native compilation for long-running or performance-critical scripts.
- Measure cold start, warm start, peak RSS, executable size, cache size and
  disk writes separately.

A JIT is not automatically a win for short scripts: startup and compilation
cost can exceed the work being accelerated. The runtime should choose based on
measured workload characteristics, not claim that GPU/JIT always makes a
script faster.

## Acceptance tests for a real implementation

1. A top-level `out("hello")` script runs without defining `main`.
2. Top-level statements execute exactly once and in source order.
3. Function declarations do not execute until called.
4. `app` mode still requires and starts at `main`.
5. Script arguments and exit codes are passed correctly.
6. Runtime errors include file, line and column and return a nonzero exit code.
7. Script mode uses the same type checker and canonical standard library as app mode.
8. Repeated `tk run` can reuse a valid cache without changing program behavior.
9. Permission-denied file/process/network operations fail safely and clearly.
10. A script can be built to `.tke` with equivalent observable behavior.

## Implementation status

This document is a design proposal. The v0.7 bootstrap does not implement
`#mode script`, top-level executable statements, module loading, a bytecode
cache, JIT, an embedding API, or the proposed standard-library modules.
Do not treat the examples or acceptance tests as working features until the
compiler and runtime implement and test them.

