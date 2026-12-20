# Tk v0.9.17 release notes

Tk token cursor foundation.

Adds zero-based token cursor bounds, peek, advance, rewind, EOF, distance and skip rules. It models cursor decisions over a future token store; it does not allocate or access a token array.

Run `make`, `make test`, and `make test-native`.

This release is verified in the development Linux environment only; Windows verification is pending user testing.
