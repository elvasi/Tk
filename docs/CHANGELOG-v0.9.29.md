# Tk v0.9.29 — Postfix AST Foundation

- Extended the compact 8-byte AST descriptor kind range with node kinds 9
  (index) and 10 (field access).
- Added shape validation for index and field nodes; both store a base node
  and a payload reference.
- Added postfix grammar decision model: calls, indexing and field access
  share the highest binding power and chain left-to-right.
- Extended postorder AST validation to reject invalid index/field child
  references and malformed node shapes.
- No active parser or dynamic AST storage was added.
