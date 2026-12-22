#!/bin/sh
# ARM64 stage 2 differential tests: native x86 output vs the small
# AArch64 emulator in tools/arm64_emulate.py. This is not a run on
# ARM hardware or qemu; it verifies the emitted instructions decode
# and execute with the same semantics as the native build.
# Usage: sh tools/arm64_tests.sh [tk-driver]
set -u
TK="${1:-./build/tk_stage1}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
fail=0

check() {
  name="$1"
  printf '%s\n' "$2" > "$TMP/prog.tk"
  if ! "$TK" build "$TMP/prog.tk" "$TMP/prog.tke" >/dev/null 2>&1; then
    echo "FAIL $name native build"; fail=1; return
  fi
  if ! "$TK" build "$TMP/prog.tk" "$TMP/prog.arm" >/dev/null 2>&1; then
    echo "FAIL $name arm build"; fail=1; return
  fi
  native="$("$TMP/prog.tke" 2>&1)"; ncode=$?
  arm="$(python3 tools/arm64_emulate.py "$TMP/prog.arm" 2>&1)"; acode=$?
  if [ "$native" = "$arm" ] && [ "$ncode" = "$acode" ]; then
    echo "PASS $name"
  else
    echo "FAIL $name native=[$native]($ncode) arm=[$arm]($acode)"; fail=1
  fi
}

reject() {
  name="$1"
  printf '%s\n' "$2" > "$TMP/prog.tk"
  if "$TK" build "$TMP/prog.tk" "$TMP/prog.arm" >/dev/null 2>&1; then
    echo "FAIL $name should be rejected on ARM64"; fail=1
  else
    echo "PASS reject $name"
  fi
}

check hello 'out("Hello, Tk!")'
check loop_if 'total=0
for i in 1..=10
 if i%2==0
  total+=i
out(total)
whl total>10
 total=total-7
out(total)'
check expr 'out(2+3*4, (2+3)*4, 0-42, 17/5, 17%5, 1000000*1000000)'
check compare 'x=7
if x>5 && x<10
 out(1)
els
 out(0)
out(x==7, x!=7, !(x==7))'
check nested_brk_cnt 'total=0
for i in 0..5
 for j in 0..5
  if j==2
   cnt
  if i==3
   brk
  total+=1
out(total)'
check step 'for i in 0..10 step 3
 out(i)'
check string_var 'msg="first"
out(msg)
msg="second"
out(msg, len(msg))'
check div_zero 'out(1/0)'
check fn_main 'fn main()->i32 {
  var count:i32=3
  count=count+4
  out(count)
  ret 0
}'

reject struct 'stc P { x:i32 }
out(1)'
reject other_fn 'fn dbl(n:i32)->i32 { ret n*2 }
out(dbl(2))'
reject array 'xs=[1,2,3]
out(xs[0])'
reject float 'out(1.5)'
reject match 'mtc 1 {
  1 => { out(1) }
}'

if [ "$fail" = 0 ]; then
  echo "ARM64 TESTS: PASS"
else
  echo "ARM64 TESTS: FAIL"
fi
exit "$fail"
