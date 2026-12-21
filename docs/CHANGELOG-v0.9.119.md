# Tk v0.9.119 — AST parent/child links

The Tk-written parser now builds a real tree: every retained AST node has
a parent index (`Parser.parents`, -1 for roots) and a depth
(`Parser.depths`). Blocks and function bodies raise the depth, so a node
links to the nearest enclosing node.

Proof: parsing its own source retains 2,220 nodes, 2,190 linked to a
parent, max depth 6; the scanner retains 1,754 nodes, 1,735 linked, max
depth 7. Self-tests assert parents always precede children and that a
return node's ancestor chain reaches its function.

Next independence step: a Tk-written type checker walking this tree.
