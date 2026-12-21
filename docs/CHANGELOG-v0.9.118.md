# Tk v0.9.118 — retained AST in the Tk parser

Independence focus: the Tk-written parser now retains every AST node it
creates, packed as `kind + token_index * 16` in `Parser.ast`, instead of
only counting nodes. Self-tests assert the retained node count equals the
sum of per-kind counts and that the first node is a function.

The parser retains 2,046 AST nodes for its own source and 1,754 for the
scanner, with zero errors, in both interpreter and native paths.

Next independence steps: parent/child links in the AST, then a Tk-written
type checker consuming it.
