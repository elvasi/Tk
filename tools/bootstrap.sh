#!/bin/sh
# Bootstrap test: Tk compiles its own compiler driver, twice.
# Stage 1 is produced by the Tk native codegen (run once via the
# C bootstrap driver build). Stage 2 is produced by stage 1 alone:
# no C, no cc, no assembler, no linker. They must be identical.
set -e
mkdir -p build
printf 'compiler/driver.tk' > build/tk_input_path.txt
./build/tk build compiler/driver.tk -o build/tk_driver0.tke >/dev/null
./build/tk_driver0.tke
cp build/tk_output build/tk_stage1
chmod +x build/tk_stage1
./build/tk_stage1
cp build/tk_output build/tk_stage2
chmod +x build/tk_stage2
cmp build/tk_stage1 build/tk_stage2
echo "Tk bootstrap: PASS (stage1 == stage2, Tk compiles Tk)"
