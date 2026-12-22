# Tk v0.9.15 Release Notes

Tk v0.9.15 adds a tested Tk-written expression-parser control model. It builds on the operator and precedence models from v0.9.14 and specifies the decisions a future Pratt parser needs when parsing prefix expressions, binary expressions, grouping and terminators.

The active compiler parser is not replaced. Full token-stream parsing, dynamic token storage and AST construction remain future work.
