#!/bin/sh
# Build a standalone Tk driver binary (written in Tk) into release/tk.
# Uses an existing Tk driver if present; falls back to the C bootstrap
# only for the very first build.
set -e
mkdir -p release build
if [ -x release/tk ]; then
  ./release/tk build compiler/driver.tk release/tk.new
  mv release/tk.new release/tk
elif [ -x build/tk_stage1 ]; then
  ./build/tk_stage1 build compiler/driver.tk release/tk
else
  make >/dev/null
  ./build/tk build compiler/driver.tk -o build/tk_driver0.tke
  ./build/tk_driver0.tke compiler/driver.tk release/tk
fi
chmod +x release/tk
./release/tk --version

