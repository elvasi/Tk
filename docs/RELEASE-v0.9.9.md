# Tk v0.9.9 release notes

Tk v0.9.9 adds a Tk-written incremental byte-stream lexer interface.

Run the interpreter implementation:

```sh
./build/tk run compiler/lexer_stream.tk
```

Run its regression suite:

```sh
./build/tk run tests/lexer_stream.tk
```

Build and execute native tests with `make test-native`.

The caller supplies one byte at a time. The module reports state transitions,
completed token kinds, delimiter reprocessing, token lengths, EOF conditions,
and source positions. It does not open files or store a complete token stream.

The current compiler still uses its legacy C bootstrap and C/GCC native backend.
No claim of a Tk-only standalone compiler is made in this release.
