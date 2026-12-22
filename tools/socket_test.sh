#!/bin/sh
# Real socket test: build the Tk HTTP server, curl it, check bytes.
set -eu
mkdir -p build
./build/tk_stage1 build examples/http_socket_server.tk build/http_socket_server >/dev/null
./build/http_socket_server 2 > build/socket_server.log 2>&1 &
pid=$!
trap 'kill $pid 2>/dev/null || true' EXIT
i=0
until curl -s -i -o build/socket_hello.txt http://127.0.0.1:18080/hello; do
  i=$((i+1))
  if [ "$i" -gt 50 ]; then echo "socket test: server did not answer"; cat build/socket_server.log; exit 1; fi
  sleep 0.1
done
curl -s -o build/socket_404.txt http://127.0.0.1:18080/nope
wait $pid
trap - EXIT
grep -q "^HTTP/1.1 200 OK" build/socket_hello.txt
grep -qx "Hello from Tk" build/socket_hello.txt
grep -qx "Not found" build/socket_404.txt
grep -qx "served" build/socket_server.log
echo "socket test: PASS"
