# Expression Parser Control Model v1

The model uses precedence climbing (Pratt-style binding-power decisions).

- Atom token kinds: identifier, integer, float and string.
- Boolean literals: `true` and `false` keyword lexemes.
- Prefix operators: unary `-` and `!`.
- Group opener: `(`; group closer: `)`.
- Infix continuation: consume a binary operator only when its precedence is at least the caller's minimum precedence.
- Left-associative operator RHS minimum: `precedence + 1`.
- Right-associative assignment RHS minimum: `precedence`.
- Prefix operand minimum: 8, above the current multiplicative level.
- Terminators include EOF, `)`, comma, semicolon and `}`.

Action IDs returned by `tk_parser_prefix_action`: 0 unsupported, 1 atom/literal, 2 unary expression, 3 grouped expression. Infix action IDs: 2 consume, 3 stop.

This is a deterministic decision layer only. It has no token cursor, source buffer, parser stack, dynamic storage or AST nodes yet.

