# Tk v0.9.18 release notes

Tk parser state foundation.

Adds parser phase validation, bounded nesting-depth transitions, prefix/infix phase transitions, completion and error-recovery state rules. It models state only; it does not allocate a parser stack or consume tokens.

Run `make`, `make test`, and `make test-native`.

This release is verified in the development Linux environment only; Windows verification is pending user testing.
