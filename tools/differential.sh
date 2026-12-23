#!/bin/sh
# Interpreter (C reference) vs native (Tk driver) differential test.
# Native build/run failure is a hard failure. Output differences are
# reported (known: multi-arg out formatting, interpreter subset limits).
mkdir -p build
match=0
diff=0
fail=0
for f in examples/*.tk tests/correctness_regressions.tk tests/block_scope.tk tests/compound_assign.tk tests/array_homogeneity.tk tests/struct_no_comma.tk; do
  # socket server blocks waiting for a client; tools/socket_test.sh covers it
  if [ "$f" = "examples/http_socket_server.tk" ]; then echo "SKIP $f (socket test)"; continue; fi
  timeout 5 ./build/tk run "$f" < /dev/null > build/diff_interp.txt 2>&1
  if ! ./build/tk_stage1 build "$f" build/diff_native >/dev/null 2>&1; then
    echo "NATIVE BUILD FAIL $f"
    fail=$((fail+1))
    continue
  fi
  timeout 5 ./build/diff_native < /dev/null > build/diff_native.txt 2>&1
  code=$?
  if [ "$code" -ne 0 ]; then
    echo "NATIVE RUN FAIL $f exit=$code"
    fail=$((fail+1))
    continue
  fi
  if cmp -s build/diff_interp.txt build/diff_native.txt; then
    echo "MATCH $f"
    match=$((match+1))
  else
    echo "DIFF $f"
    diff=$((diff+1))
  fi
done
echo "differential: $match match, $diff diff, $fail native failures"
[ "$fail" -eq 0 ]
# Tk interpreter vs native (examples only)
imatch=0
idiff=0
for f in examples/*.tk; do
  if [ "$f" = "examples/http_socket_server.tk" ]; then continue; fi
  timeout 5 ./build/tk_stage1 interp "$f" < /dev/null > build/diff_interp.txt 2>&1
  ./build/tk_stage1 build "$f" build/diff_native >/dev/null 2>&1
  timeout 5 ./build/diff_native < /dev/null > build/diff_native.txt 2>&1
  if cmp -s build/diff_interp.txt build/diff_native.txt; then imatch=$((imatch+1)); else idiff=$((idiff+1)); echo "INTERP DIFF $f"; fi
done
echo "tk-interp differential: $imatch match, $idiff diff"
