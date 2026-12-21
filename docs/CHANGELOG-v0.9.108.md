# Tk v0.9.108 — text file I/O

- Tk programs can now read and write text files in both execution paths (`tk run` and native `.tke`):
  - `fs.read(path)` returns the file contents as `str`.
  - `fs.write(path,text)` writes text and returns `bol` true on success.
  - `fs.exists(path)` returns whether a readable file exists at the path.
- `len(text)` returns the byte length of a string, and `text[i]` returns the byte at index `i`, bounds-checked. Together with arrays and `whl`, this is enough for a Tk program to scan a source file byte by byte.
- `fs.read` validates UTF-8 and rejects invalid text or embedded NUL bytes with a runtime error. Missing/unreadable files and failed writes are runtime errors in the current subset; a future `res`/`opt` API should make these recoverable.
- Paths are interpreted relative to the process working directory, as in C. Writes currently replace the destination directly; atomic replacement, byte buffers, directories, permissions/capabilities, and file handles remain future work.
- Example: `examples/file_io.tk`. Regression test: `tests/file_io.tk`, run by both `make test` and `make test-native`.

Tk is still not self-hosted: the active compiler remains the C11 bootstrap, and `tk build` still emits temporary C and invokes the host `cc`.
