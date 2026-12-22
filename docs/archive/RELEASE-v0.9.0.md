# Tk v0.9.0

**Milestone:** Compact Registry Runtime

This release makes the compact CLI and vocabulary registries executable as Tk
source. It is a source/runtime milestone; the compiler itself remains v0.7.0
C11 bootstrap.

### Build and test

```sh
make
make test
make test-native
```

Expected new test output:

```text
Tk compact registry: PASS
Checked CLI entries: 23
Checked vocabulary entries: 97
```

### Important limitation

The short CLI commands are registered and tested by Tk code but are not yet
accepted by `build/tk` as top-level compiler commands. Activating them requires
porting the compiler argument/file handling into Tk, after the language gains
file I/O, module loading and process argument APIs.
