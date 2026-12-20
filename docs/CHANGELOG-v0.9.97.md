# Tk v0.9.97

## Self-hosting compiler: lexer-to-parser handoff

- Extended `compiler/selfhost_lexer.tk` with a sequential parser for `identifier = non-negative-i32 ;`.
- Parser consumes token records directly from the Tk-written scanner; no token vector is allocated.
- Added decimal conversion with signed-i32 upper-bound checks and malformed grammar rejection.
- Added interpreter and native tests for a valid assignment, wrong operator, missing semicolon, and integer overflow.

## Verified limits

- Source is still supplied as a packed seven-byte ASCII scalar.
- The accepted grammar is only a small frontend proof, not general Tk syntax.
- No source-file reader, dynamic token storage, general expression parser, AST allocator, or independent native backend exists yet.
- Active compiler remains the legacy C bootstrap.
