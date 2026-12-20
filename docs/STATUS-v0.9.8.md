# Tk v0.9.8 status

| Subsystem | State | Evidence |
|---|---|---|
| Byte classifier | foundation | Tk-written ASCII byte classes and tests |
| Incremental lexer state machine | foundation | Tk-written state transitions and tests |
| Whole-file lexer | missing | No indexed strings, byte buffers or file reader |
| Token storage | missing | No dynamic token array |
| Source positions | missing | No scanner cursor / line-column tracking |
| Parser | legacy | Existing parser remains in C bootstrap |
| Type checker | legacy | Existing checker remains in C bootstrap |
| IR | missing | No Tk-owned IR |
| Native code generation | legacy | Temporary C generation and host compiler |
| Self-hosting | missing | Tk cannot compile itself |
| TKS status | foundation | Executable Tk source; no independent declarative parser |

A state is not a percentage. It changes only when implementation and tests
support the claim.
