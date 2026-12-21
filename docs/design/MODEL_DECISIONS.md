# Tk language model decisions

## General-purpose language with first-class scripting workflow

Tk is not to be restricted to a small scripting-only language. It should make
small automation scripts easy while retaining the ability to build large
applications, games, AI systems, system software and eventually a freestanding
OS.

The language should have one core grammar and one standard library across
script/app/system/bare modes. Modes select entry behavior, runtime services,
permissions and target constraints; they must not create incompatible dialects.

## Script mode rules proposed for v0.9

- `#mode script` enables top-level executable statements.
- Execution begins at the first executable top-level statement.
- Declarations and imports are prepared before execution; statements retain
  source order.
- `#mode app` continues to use `fn main()` as its entry point.
- Script files retain the `.tk` extension.
- Script mode can be interpreted, bytecode-cached, JIT-compiled or AOT-compiled.
- No automatic network/process/file access without the relevant capability.

## Vocabulary policy

- One canonical keyword or API per operation.
- Shorten frequent words only when the result remains unambiguous.
- Do not introduce synonyms as permanent language features.
- Keep domain distinctions explicit: `out` is console output; `fs.write` is
  filesystem output; `proc.run` starts a process.
- Any breaking keyword change requires a language-version boundary and a
  formatter/migration tool. Existing v0.7 source must not silently change.

## Non-goals

- Do not make all Tk programs interpreted.
- Do not create a second scripting-only language.
- Do not require a JIT or GPU for simple automation.
- Do not load arbitrary native plugins with unrestricted permissions.

