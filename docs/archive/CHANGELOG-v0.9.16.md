# Tk v0.9.16

- Added Tk-written 64-bit AST descriptor model (8 bytes per node).
- Added 15-bit field packing/decoding for kind, operator, left/payload and right references.
- Added node-shape validation for leaf, unary, binary and call nodes.
- Added interpreter and native regression tests and Make targets.
- No C source changed. Dynamic AST allocation and token-consuming parsing remain unavailable.
