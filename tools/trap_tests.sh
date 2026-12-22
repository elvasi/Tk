#!/bin/sh
# Native traps must exit nonzero, not crash silently with wrong result.
mkdir -p build
fail=0
check_trap() {
  name="$1"; src="$2"
  printf '%s\n' "$src" > build/trap_case.tk
  ./build/tk_stage1 build build/trap_case.tk build/trap_case >/dev/null 2>&1 || { echo "BUILD FAIL $name"; fail=1; return; }
  timeout 5 ./build/trap_case >/dev/null 2>&1
  code=$?
  if [ "$code" -eq 0 ]; then echo "NO TRAP $name"; fail=1; else echo "TRAP OK $name exit=$code"; fi
}
check_trap div_zero 'fn main()->i32 { let x:i64=1/0; out(x); ret 0 }'
check_trap mod_zero 'fn main()->i32 { let x:i64=1%0; out(x); ret 0 }'
check_trap overflow 'fn main()->i32 { let x:i64=9223372036854775807+1; out(x); ret 0 }'
check_trap bounds 'fn main()->i32 { var xs:array=[1,2]; out(xs[5]); ret 0 }'
check_trap unwrap_none 'fn main()->i32 { out(unwrap(none)); ret 0 }'
exit $fail
