# Networking in Tk

## Stage 1: HTTP protocol layer

`stdlib/http.tk` parses a request line (method, path), routes known
paths, and generates exact HTTP/1.1 response bytes with status line,
`Content-Type`, `Content-Length`, and `Connection: close`.
`examples/http_server.tk` is verified native and in the interpreter,
and runs in `tk suite`.

## Stage 2 (done): Linux socket builtins

Native Linux programs can use:

- `net.listen(port)` — bind 127.0.0.1 and listen; returns a socket
  descriptor, or -1 on failure
- `net.accept(server)` — accept one connection; returns a client
  descriptor, or -1
- `net.read(client)` — read once, up to 8191 bytes, as a string
- `net.write(client, text)` — write all bytes; returns the byte
  count, or -1
- `net.close(fd)` — close a descriptor

`examples/http_socket_server.tk` is a real HTTP server: build it,
run it, then `curl http://127.0.0.1:18080/hello`. It serves a
request count from `argv(1)` (default 1) and exits.
`tools/socket_test.sh` (or `make socket-test`) builds it, curls
`/hello` and a missing path, and checks the status line and bodies.

## Stage 3: Windows Winsock

The same `net.*` builtins now compile for Windows: the PE writer
imports `ws2_32.dll` (WSAStartup, socket, bind, listen, accept,
recv, send, closesocket) next to kernel32, and native codegen emits
Winsock routines with the same 127.0.0.1-only, one-read semantics.
`tk build examples/http_socket_server.tk server.exe` produces a PE
whose import table was verified with objdump. It has not been run
on Windows yet: that still needs a laptop Winsock test. The
Windows clean build itself was laptop-verified by elvasi on
2026-12-24 (commit `7516010`); Winsock was not part of that test.

## Honest limits

- Linux and Windows native. macOS, ARM64, the Tk interpreter, and
  the C reference return -1 (empty string for `net.read`) today.
- Windows sockets are compile/import-verified only, not run yet.
- Binds 127.0.0.1 only; no external interface, DNS, or IPv6 yet.
- One read per request: no keep-alive, request bodies, header
  parsing beyond the request line, concurrency, or async I/O.
- No TLS. TLS must come from a platform library, never hand-rolled
  cryptography.

## Next stages

1. Run Winsock on the Windows laptop; macOS socket path, then ARM64.
2. Keep-alive, request bodies, and header parsing.
3. TLS through a platform library.
