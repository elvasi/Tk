# Tk v0.9.113 — scanner line/column diagnostics

Independence step: the Tk-written scanner now reports where errors are, not
just that they exist.

- Added `scan_line(src, offset)`, `scan_col(src, offset)`, and
  `scan_first_error(tokens)` to `compiler/file_scanner.tk`, written in Tk.
- `scan_report` prints `first error at line L col C` when a file has error
  tokens.
- Self-test asserts an unterminated string on line 2 is reported at line 2,
  column 12, in both interpreter and native runs.
- Scanner internals now use `for` loops (dogfooding v0.9.112).

Independence path from here: module loading so Tk-written components can be
imported instead of copied, a Tk-written parser consuming the scanner token
array, capacity-aware array growth, then direct code generation without
generated C / host `cc`, and bootstrap-equivalence tests (Tk compiles Tk).
