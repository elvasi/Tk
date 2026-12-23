#!/bin/sh
# Runtime traps must exit nonzero, not crash silently with a wrong
# result. Narrow-integer cases run in every backend: native x86
# (Tk driver), Tk interpreter, C reference interpreter and
# generated C (C bootstrap build). Needs build/tk_stage1 and
# build/tk; `make trap-test` builds both first.
mkdir -p build
fail=0
check_trap() {
  name="$1"; src="$2"
  printf '%s\n' "$src" > build/trap_case.tk
  ./build/tk_stage1 build build/trap_case.tk build/trap_case >/dev/null 2>&1 || { echo "BUILD FAIL $name"; fail=1; return; }
  timeout 5 ./build/trap_case >/dev/null 2>&1
  code=$?
  # Exit must be exactly 1: a segfault (139) is a crash, not a trap.
  if [ "$code" -eq 1 ]; then echo "TRAP OK $name exit=$code"; else echo "NO TRAP $name exit=$code"; fail=1; fi
}
check_trap_all() {
  name="$1"; src="$2"
  printf '%s\n' "$src" > build/trap_case.tk
  ok=1
  ./build/tk_stage1 build build/trap_case.tk build/trap_case >/dev/null 2>&1 || ok=0
  timeout 5 ./build/trap_case >/dev/null 2>&1; [ "$?" -ne 1 ] && ok=0
  timeout 5 ./build/tk_stage1 interp build/trap_case.tk >/dev/null 2>&1; [ "$?" -ne 1 ] && ok=0
  timeout 5 ./build/tk run build/trap_case.tk >/dev/null 2>&1; [ "$?" -ne 1 ] && ok=0
  ./build/tk build build/trap_case.tk -o build/trap_case_c.tke >/dev/null 2>&1 || ok=0
  timeout 5 ./build/trap_case_c.tke >/dev/null 2>&1; [ "$?" -ne 1 ] && ok=0
  if [ "$ok" -eq 1 ]; then echo "TRAP OK $name (native+interp+C+generated C)"; else echo "NO TRAP $name in some backend"; fail=1; fi
}
check_trap div_zero 'fn main()->i32 { let x:i64=1/0; out(x); ret 0 }'
check_trap_all float_div_zero 'fn main()->i32 { var x:f64=1.0; out(x/0.0); ret 0 }'
check_trap mod_zero 'fn main()->i32 { let x:i64=1%0; out(x); ret 0 }'
check_trap overflow 'fn main()->i32 { let x:i64=9223372036854775807+1; out(x); ret 0 }'
check_trap bounds 'fn main()->i32 { var xs:array=[1,2]; out(xs[5]); ret 0 }'
check_trap str_far_index 'fn main()->i32 { var s:str="hi"; out(s[1000000]); ret 0 }'
check_trap str_neg_index 'fn main()->i32 { var s:str="hi"; out(s[0-1]); ret 0 }'
check_trap str_past_nul 'fn main()->i32 { var s:str="hi"; out(s[2]); ret 0 }'
check_trap unwrap_none 'fn main()->i32 { out(unwrap(none)); ret 0 }'
check_trap_all i32_assign 'fn main()->i32 { var x:i32=2147483647; x=x+1; out(x); ret 0 }'
check_trap_all i32_decl 'fn main()->i32 { var x:i32=2147483648; out(x); ret 0 }'
check_trap_all i8_param 'fn f(v:i8)->i64 { ret v } fn main()->i32 { out(f(128)); ret 0 }'
check_trap_all u8_return 'fn f()->u8 { ret 256 } fn main()->i32 { out(f()); ret 0 }'
check_trap_all u32_negative 'fn main()->i32 { var x:u32=0; x=x-1; out(x); ret 0 }'
check_trap_all i16_field 'stc Point { x:i16 } fn main()->i32 { var p:Point=Point{x:1}; p.x=32768; out(p.x); ret 0 }'
check_trap_all step_zero 'fn main()->i32 { for i in 0..10 step 0 { out(i) } ret 0 }'
check_trap_all step_zero_var 'fn main()->i32 { var s:i32=0; for i in 0..10 step s { out(i) } ret 0 }'
check_trap_all shift_64 'fn main()->i32 { out(1<<64); ret 0 }'
check_trap_all shift_negative 'fn main()->i32 { out(8>>-1); ret 0 }'
check_trap_all shift_var 'fn main()->i32 { var n:i64=64; out(1<<n); ret 0 }'
check_trap_all neg_int_min 'fn main()->i32 { var x:i64=-9223372036854775808; out(-x); ret 0 }'
check_trap_all argv_far 'fn main()->i32 { out(argv(99)); ret 0 }'
check_trap_all argv_negative 'fn main()->i32 { out(argv(0-1)); ret 0 }'
check_trap_all slice_far 'fn main()->i32 { out(str.slice("hello",0,99)); ret 0 }'
check_trap_all slice_negative 'fn main()->i32 { out(str.slice("hello",0-1,3)); ret 0 }'
check_trap_all slice_reversed 'fn main()->i32 { out(str.slice("hello",3,1)); ret 0 }'
exit $fail
