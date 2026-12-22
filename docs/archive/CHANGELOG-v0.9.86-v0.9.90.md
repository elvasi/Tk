# Tk v0.9.86–v0.9.90

- v0.9.86: Added UTF-8 scalar lower/upper boundary tests for 2-, 3-, and 4-byte encodings.
- v0.9.87: Added explicit decoder reset and failed-state queries, with regression checks.
- v0.9.88: Added `compiler/token_record.tk`, a pure-Tk API for descriptor packing and field access alongside source offsets.
- v0.9.89: Added token-record span and offset boundary validation, including EOF and source-end cases.
- v0.9.90: Added the module to interpreter and native test targets; updated project status and documentation.

## Verification scope

These are executable pure-Tk scalar APIs. Token record access validates a caller-supplied descriptor/offset pair; it does not provide indexed storage, a dynamic token vector, source-file reading, or active compiler integration. Native `.tke` builds still use the existing C bootstrap and host C compiler.
