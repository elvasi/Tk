# Tk v0.9.9 — Incremental byte-stream lexer

## Added
- `compiler/lexer_stream.tk`: Tk-written incremental byte classification and state feeding.
- Token emission-kind reporting for identifiers, integers, floats, strings, operators and punctuation.
- Reprocess signalling for delimiters that end a token.
- EOF classification for incomplete strings/comments and pending tokens.
- Source cursor primitives for byte offset, line and column, including CRLF handling.
- Token-start and incremental token-length helpers.
- Regression coverage in `tests/lexer_stream.tk`.
- TKS project status now records the incremental stream lexer separately.

## Limits
- This is an incremental byte-at-a-time lexer interface, not a whole-file scanner.
- The current language still lacks indexed strings, dynamic arrays, byte-buffer allocation and file reading.
- The parser, type checker, runtime and native backend remain legacy bootstrap components.
- No self-hosting or removal of the C/GCC bootstrap is claimed.

## Implementation language
All new lexer implementation and test logic in this release is `.tk`. The existing C bootstrap source is unchanged.
