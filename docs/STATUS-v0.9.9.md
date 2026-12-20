# Tk v0.9.9 status

| Subsystem | State | Evidence |
|---|---|---|
| ASCII byte classification | foundation | Tk-written classifier and tests |
| Incremental lexer states | foundation | Tk-written state transition model |
| Byte-stream feed | foundation | `compiler/lexer_stream.tk` |
| Token event classification | foundation | `tk_stream_emit_kind`, `tk_stream_reprocess` |
| Source cursor | foundation | offset, line and column functions; CRLF tests |
| Token length tracking | foundation | incremental length helper tests |
| Whole-file lexer | missing | No indexed source strings, byte buffers or file reader |
| Dynamic token storage | missing | No dynamic arrays |
| Parser | legacy | Existing parser remains in bootstrap |
| Type checker | legacy | Existing checker remains in bootstrap |
| IR | missing | No Tk-owned IR |
| Native code generation | legacy | Temporary C generation and host compiler |
| Self-hosting | missing | Tk cannot compile itself |
| TKS status | foundation | Executable Tk source; no independent declarative parser |

A foundation status means tested partial functionality, not a completed subsystem.
