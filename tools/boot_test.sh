#!/bin/sh
# Tk OS boot image tests: build stage 2/3 images with the Tk driver
# and execute them in tools/boot_emulate.py (real-mode subset +
# BIOS int 0x10/0x13/0x16). Not a qemu or hardware boot proof.
# Usage: sh tools/boot_test.sh [tk-driver]
set -u
TK="${1:-./build/tk_stage1}"
fail=0

"$TK" build os/boot_sector2.tk build/boot2 >/dev/null || fail=1
./build/boot2 >/dev/null || fail=1
out2="$(python3 tools/boot_emulate.py build/tk_boot2.img)" || fail=1
case "$out2" in
  *"Tk OS stage 2 loading"*"Tk OS stage 2 kernel"*) echo "PASS boot stage2" ;;
  *) echo "FAIL boot stage2 [$out2]"; fail=1 ;;
esac

"$TK" build os/boot_sector3.tk build/boot3 >/dev/null || fail=1
./build/boot3 >/dev/null || fail=1
out3="$(python3 tools/boot_emulate.py build/tk_boot3.img --keys 'hello tk\r')" || fail=1
case "$out3" in
  *"Tk OS stage 3 loading"*"> hello tk"*"Tk OS stage 3 done"*) echo "PASS boot stage3 keyboard echo" ;;
  *) echo "FAIL boot stage3 [$out3]"; fail=1 ;;
esac

if [ "$fail" = 0 ]; then echo "BOOT TESTS PASS"; else echo "BOOT TESTS FAIL"; fi
exit "$fail"
