# Tk v0.9.42

## Parser-control precedence synchronization

The parser-control module and its regression copy were still carrying the old eight-level precedence table after the shared precedence model had moved to v2. That mismatch is now corrected. Both parser-control copies use the same twelve levels, recognize `|`, `^`, `&`, `<<`, `>>`, and classify `~` as a prefix-only operator. The prefix operand threshold is now 12, matching the unary precedence level instead of the stale value 8.

Regression tests cover precedence version/count, bitwise operator classes, shift binding, prefix `~`, binary RHS threshold, and right-associative assignment.

## Boundary

This removes a real inconsistency between two Tk-written compiler contracts. It remains parser-control logic, not a token-consuming parser: no source token stream is consumed and no AST nodes are constructed by this module.
