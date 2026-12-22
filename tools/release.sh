#!/bin/sh
# Build the release pack into release/:
#   tk / tk-linux   Linux ELF driver (written in Tk)
#   tk-windows.exe  Windows PE driver
#   tk-mac.mac      macOS Mach-O driver (stage 1, unverified on a Mac)
#   SHA256SUMS.txt  checksums of the three binaries
#
# The binaries are NOT committed to git (release/ in git holds only
# RELEASE_NOTES.md and SHA256SUMS.txt). Publishing them as a GitHub
# Release is a manual step for the maintainer; see docs/RELEASING.md.
# This script only prepares the local pack.
set -e
cd "$(dirname "$0")/.."
mkdir -p release build
if [ -x build/tk_stage1 ]; then
  TK=./build/tk_stage1
elif [ -x release/tk ]; then
  TK=./release/tk
else
  make >/dev/null
  ./build/tk build compiler/driver.tk -o build/tk_driver0.tke
  TK=./build/tk_driver0.tke
fi
"$TK" build compiler/driver.tk release/tk.new
mv release/tk.new release/tk
chmod +x release/tk
cp release/tk release/tk-linux
chmod +x release/tk-linux
"$TK" build compiler/driver.tk release/tk-windows.exe
"$TK" build compiler/driver.tk release/tk-mac.mac
chmod +x release/tk-mac.mac
./release/tk --version
if command -v sha256sum >/dev/null 2>&1; then
  (cd release && sha256sum tk-linux tk-windows.exe tk-mac.mac > SHA256SUMS.txt)
elif command -v shasum >/dev/null 2>&1; then
  (cd release && shasum -a 256 tk-linux tk-windows.exe tk-mac.mac > SHA256SUMS.txt)
else
  echo "warning: no sha256sum/shasum found; SHA256SUMS.txt not updated" >&2
fi
echo "Release pack prepared in release/ (binaries are not in git)."
echo "Manual next step: publish a GitHub Release with tk-linux,"
echo "tk-windows.exe, tk-mac.mac and SHA256SUMS.txt attached."
echo "See docs/RELEASING.md."
