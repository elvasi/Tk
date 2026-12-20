# Tk v0.9.19 release notes

Tk AST graph validation foundation.

Adds postorder AST child-reference validation and node-shape checks for leaf, unary, binary and call nodes. The lower-child-ID rule prevents cycles in a future postorder tree; actual node storage/traversal is not implemented.

Run `make`, `make test`, and `make test-native`.

This release is verified in the development Linux environment only; Windows verification is pending user testing.
