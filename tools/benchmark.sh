#!/bin/sh
set -e
cd benchmarks
../release/tk build sum.tk sum_tk >/dev/null
../release/tk build fib.tk fib_tk >/dev/null
cc -O2 -o sum_c sum.c; cc -O2 -o fib_c fib.c
for x in "./sum_tk" "./sum_c" "python3 sum.py" "./fib_tk" "./fib_c" "python3 fib.py"; do
  echo "== $x"; time $x
done

