#!/bin/sh
# ARM64 stage 5 differential tests: native x86 output vs the small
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
check int_min_print 'out(0-9223372036854775807-1)'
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
check bool_multi 'out(true,false,1<2,"x",42)
b=2<1
out(b,!(2<1))
out()'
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
check step_negative 'for i in 10..0 step -3
 out(i)'
check step_variable 'step=2
for i in 0..6 step step
 out(i)'
check step_large 'for i in 0..1000 step 200
 out(i)'
check step_zero 'for i in 0..10 step 0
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

check fn_call 'fn dbl(n:i32)->i32 { ret n*2 }
out(dbl(21))'
check fib_recursion 'fn fib(n)
 if n<2
  ret n
 ret fib(n-1)+fib(n-2)
out(fib(15))'
check fn_locals 'fn sum_to(n)
 total=0
 for i in 1..=n
  total+=i
 ret total
out(sum_to(10), sum_to(5))'
check mutual_recursion 'fn is_even(n)
 if n==0
  ret 1
 ret is_odd(n-1)
fn is_odd(n)
 if n==0
  ret 0
 ret is_even(n-1)
out(is_even(10), is_odd(7))'
check fn_main_call 'fn square(n:i32)->i32 { ret n*n }
fn main()->i32 {
  out(square(9))
  ret 0
}'

# Android PIE stage 3: ET_DYN + PT_INTERP linker64 + DT_NEEDED libc.so,
# code still emulates identically. Bionic shape, not a device run.
printf '%s\n' 'fn fib(n)
 if n<2
  ret n
 ret fib(n-1)+fib(n-2)
out(fib(10))' > "$TMP/prog.tk"
if "$TK" build "$TMP/prog.tk" "$TMP/prog.apie" >/dev/null 2>&1; then
  pie_out="$(python3 tools/arm64_emulate.py "$TMP/prog.apie" 2>&1)"; pie_code=$?
  pie_type="$(python3 -c "
import struct,sys
d=open(sys.argv[1],'rb').read()
phoff=struct.unpack_from('<Q',d,32)[0]; phnum=struct.unpack_from('<H',d,56)[0]
interp=b''; needed=False; strtab=0
for i in range(phnum):
    t,flags,off,va,pa,fsz,msz,al=struct.unpack_from('<IIQQQQQQ',d,phoff+i*56)
    if t==3: interp=d[off:off+fsz]
    if t==2:
        for j in range(fsz//16):
            tag,val=struct.unpack_from('<qQ',d,off+j*16)
            if tag==5: strtab=val
            if tag==1: needed=True
print(struct.unpack_from('<H',d,16)[0], struct.unpack_from('<H',d,18)[0], interp.decode().strip(chr(0)), needed, d[strtab:strtab+8].decode().strip(chr(0)))
" "$TMP/prog.apie")"
  if [ "$pie_out" = "55" ] && [ "$pie_code" = 0 ] && [ "$pie_type" = "3 183 /system/bin/linker64 True libc.so" ]; then
    echo "PASS android_pie"
  else
    echo "FAIL android_pie out=[$pie_out]($pie_code) type=[$pie_type]"; fail=1
  fi
else
  echo "FAIL android_pie build"; fail=1
fi

# ARM64 Mach-O stage 2 shape: dyld + libSystem load commands + LC_MAIN,
# header parse + emulator. Still unsigned, not run on Apple hardware.
printf '%s\n' 'xs=[40,2]
out(xs[0]+xs[1])
out("Hello, Tk!")' > "$TMP/prog.tk"
if "$TK" build "$TMP/prog.tk" "$TMP/prog.amach" >/dev/null 2>&1; then
  amach_out="$(python3 tools/arm64_emulate.py "$TMP/prog.amach" 2>&1)"; amach_code=$?
  amach_type="$(python3 -c "
import struct,sys
m=open(sys.argv[1],'rb').read()
ncmds=struct.unpack_from('<I',m,16)[0]; off=32; names=[]
for i in range(ncmds):
    cmd,size=struct.unpack_from('<II',m,off)
    if cmd==15: names.append(m[off+12:off+size].split(bytes([0]))[0].decode())
    if cmd==12: names.append(m[off+24:off+size].split(bytes([0]))[0].decode())
    off+=size
print(hex(struct.unpack_from('<I',m,0)[0]), hex(struct.unpack_from('<I',m,4)[0]), ncmds, ' '.join(names), off)
" "$TMP/prog.amach")"
  if [ "$amach_out" = "42
Hello, Tk!" ] && [ "$amach_code" = 0 ] && [ "$amach_type" = "0xfeedfacf 0x100000c 4 /usr/lib/dyld /usr/lib/libSystem.B.dylib 216" ]; then
    echo "PASS arm64_macho"
  else
    echo "FAIL arm64_macho out=[$amach_out]($amach_code) type=[$amach_type]"; fail=1
  fi
else
  echo "FAIL arm64_macho build"; fail=1
fi

# Script body plus use import: library self-test main is stripped.
printf '%s\n' 'fn dbl(n:i32)->i32 { ret n*2 }' 'fn main()->i32 { out(0); ret 0 }' > "$TMP/lib.tk"
printf '%s\n' 'use "lib.tk"' 'x=dbl(20)' 'if x==40' ' out(x+2)' 'els' ' out(0)' > "$TMP/prog.tk"
if "$TK" build "$TMP/prog.tk" "$TMP/prog.arm" >/dev/null 2>&1; then
  arm_import_out="$(python3 tools/arm64_emulate.py "$TMP/prog.arm" 2>&1)"; arm_import_code=$?
  if [ "$arm_import_out" = "42" ] && [ "$arm_import_code" = 0 ]; then
    echo "PASS script_import"
  else
    echo "FAIL script_import out=[$arm_import_out]($arm_import_code)"; fail=1
  fi
else
  echo "FAIL script_import build"; fail=1
fi

reject string_param 'fn hi(s:str)->i32 { ret 1 }
out(hi("x"))'
reject wrong_argc 'fn dbl(n:i32)->i32 { ret n*2 }
out(dbl(1,2))'
check array 'xs=[10,20,30]
out(xs[1], len(xs))
xs[1]=99
for x in xs
 out(x)'
check array_expr_index 'xs=[5,6,7]
i=1
out(xs[i+1], xs[0]+xs[2])'
check string_stage4 'msg="hi"
out(msg+"!", msg[0], len(msg))
out(msg=="hi", msg!="yo")'
check bounds_trap 'xs=[1,2]
out(xs[5])'
check overflow_i32 'fn main()->i32 {
  var x:i32=2147483647
  x=x+1
  out(x)
  ret 0
}'
check narrow_u8 'fn main()->i32 {
  var x:u8=255
  out(x)
  ret 0
}'
check string_negative_trap 'msg="hi"
out(msg[0-1])'
reject float 'out(1.5)'
check struct_fields 'stc Point { x:i32, y:i32 }
var p:Point=Point{x:3, y:4}
p.x=p.x+1
p.y+=10
out(p.x, p.y, p.x+p.y)'
check struct_script 'stc Pair { a:i32, b:i32 }
p=Pair{a:20, b:22}
out(p.a+p.b)'
check struct_fn_local 'stc Point { x:i32, y:i32 }
fn manhattan(n)
 var p:Point=Point{x:n, y:n*2}
 ret p.x+p.y
out(manhattan(7), manhattan(1))'
check enum_match 'enm Shape { Circle(i32), Square }
var s:Shape=Shape.Circle(5)
mtc s {
  Circle(r) => { out(r) }
  Square => { out(0) }
}
s=Shape.Square
mtc s {
  Circle(r) => { out(r) }
  Square => { out(99) }
}'
check enum_match_literal 'enm Shape { Circle(i32), Square }
mtc Shape.Circle(6) {
  Circle(r) => { out(r*7) }
  _ => { out(0) }
}'
check struct_enum_together 'stc Point { x:i32, y:i32 }
enm Shape { Circle(i32), Square }
var p:Point=Point{x:3, y:4}
var s:Shape=Shape.Circle(p.x+p.y)
mtc s {
  Circle(r) => { out(r) }
  Square => { out(0) }
}'
reject struct_string_field 'stc P { x:str }
var p:P=P{x:"hi"}
out(1)'
reject struct_param 'stc P { x:i32 }
fn get(p:P)->i32 { ret p.x }
var q:P=P{x:1}
out(get(q))'
reject whole_struct 'stc P { x:i32 }
var p:P=P{x:1}
out(p)'
reject match_int 'mtc 1 {
  1 => { out(1) }
}'

check literals 'out(0xFF, 0b1010_0101, 1_000_000, -9223372036854775808)'
check shift_bounds 'out(1<<63, -1>>63, 1<<2<<1)'
check shift_trap 'out(1<<64)'
check shift_neg_trap 'out(8>>-1)'
check neg_int_min_trap 'x=-9223372036854775808
out(-x)'
check nested_brk_after_inner 'total=0
i=0
whl i<10
 j=0
 whl j<10
  j=j+1
  if j==3
   brk
 total=total+j
 i=i+1
 if i==2
  brk
out(total)'

check block_scope 'fn main()->i32 { var x:i32=1 if true { var x:i32=2 out(x) } out(x) if true { var x:i32=x+10 out(x) } out(x) { var x:i32=3 out(x) } out(x) ret 0 }'
check block_scope_types 'fn main()->i32 { var s:str="outer" if true { var s:i32=3 out(s) } out(s) var a:array=[4,5] if true { var a:i32=7 out(a) } out(a[1]) for a in a { out(a) } out(a[0]) ret 0 }'
check block_scope_fn 'fn f(x:i32)->i32 { if true { var x:i32=9 out(x) } out(x) ret x }
fn main()->i32 { out(f(5)) var n:i32=7 for n in 0..2 { out(n) } out(n) ret 0 }'
check block_scope_match 'enm Shape { Circle(i32), Square }
fn main()->i32 { var n:i32=7 mtc Shape.Circle(3) { Circle(n) => { out(n) } Square => { out(0) } } out(n) ret 0 }'
check compound_in_fn 'fn main()->i32 { var x:i32=2 x+=3 x*=2 out(x) var xs:array=[1,2] xs[1]+=20 out(xs[1]) ret 0 }'

if [ "$fail" = 0 ]; then
  echo "ARM64 TESTS: PASS"
else
  echo "ARM64 TESTS: FAIL"
fi
exit "$fail"
