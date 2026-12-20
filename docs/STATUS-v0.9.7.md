# Tk v0.9.7 Status

The canonical executable status report is `project/status.tks`.

| Subsystem | State | Meaning |
|---|---|---|
| Source lexer | planned | No Tk-written character scanner yet |
| Token model | foundation | Token kinds and exact lexeme registry exist in Tk |
| Parser | legacy | Existing parser remains in the bootstrap |
| Type checker | legacy | Existing type checker remains in the bootstrap |
| Intermediate representation | missing | No Tk-owned IR pipeline yet |
| Code generation | legacy | Existing native backend remains external to Tk source |
| Runtime | legacy | Existing bootstrap runtime remains |
| Standard library | foundation | Tk-written math, geometry and compact vocabulary functions exist |
| Self-hosting | missing | Tk cannot compile itself yet |
| UI | missing | No Tk UI framework yet |
| Web | missing | No Tk web framework yet |
| OS | missing | No Tk kernel yet |
| AI | planned | Architecture is planned, framework not implemented |

Do not interpret these states as percentage completion. A state changes only when implementation and tests support it.
