# Networking in Tk

## Stage 1 (done): HTTP protocol layer

`stdlib/http.tk` parses a request line (method, path), routes known
paths, and generates exact HTTP/1.1 response bytes with status line,
`Content-Type`, `Content-Length`, and `Connection: close`.
`examples/http_server.tk` is verified native and in the interpreter,
and runs in `tk suite`.

## Honest limits

There is no socket yet. A Tk program cannot listen on a port, accept
a connection, or speak TLS today.

## Next stages

1. Socket builtins: `net.listen(port)`, `net.accept`, `net.read`,
   `net.write`, `net.close` over POSIX sockets on Linux/macOS and
   Winsock on Windows, following the existing `fs.*` builtin pattern
   in native codegen, type checker, interpreter, and C reference.
2. A real server loop example serving `http_handle` responses.
3. Keep-alive, request bodies, and header parsing.
4. TLS through a platform library; never hand-rolled cryptography.
