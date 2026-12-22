#!/bin/sh
# Interpreter vs native differential test for examples.
set +e
mkdir -p build
for f in examples/hello.tk examples/math.tk examples/for_loops.tk examples/while.tk; do
  ./build/tk run "$f" > build/diff_interp.txt 2>&1 || true
  ./build/tk_stage1 build "$f" build/diff_native >/dev/null
  ./build/diff_native > build/diff_native.txt 2>&1 || true
  if cmp -s build/diff_interp.txt build/diff_native.txt; then echo "MATCH $f"; else echo "DIFF $f"; diff build/diff_interp.txt build/diff_native.txt || true; fi
done
