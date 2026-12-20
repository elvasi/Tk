# Tk v0.9.8 release notes

This release advances the Tk-written compiler front end with a byte classifier
and incremental lexer state machine. It is a foundation, not a complete lexer.
See `docs/LEXER_CORE-v0.9.8.md` for implemented behavior and limitations.

Build and test:

```sh
make
make test
make test-native
```
