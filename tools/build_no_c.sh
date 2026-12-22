#!/bin/sh
# Build Tk with Tk only, no C compiler.
# Uses a shipped Tk driver binary from release/ to compile
# compiler/driver.tk into build/tk.
#
# Important: release/ in a fresh git clone contains only
# RELEASE_NOTES.md and SHA256SUMS.txt. The binaries
# (tk-linux, tk-windows.exe, tk-mac.mac) are NOT in git; they are
# prepared locally and belong in a GitHub Release, which is not
# published yet. So on a fresh clone this script cannot work until
# you either download a release binary into release/ or build the
# driver once with the C bootstrap (make bootstrap, see below).
set -e
cd "$(dirname "$0")/.."
mkdir -p build
case "$(uname -s 2>/dev/null || echo unknown)" in
  Linux) TK=release/tk-linux ;;
  Darwin) TK=release/tk-mac.mac ;;
  MINGW*|MSYS*|CYGWIN*) TK=release/tk-windows.exe ;;
  *) TK=release/tk-linux ;;
esac
if [ ! -f "$TK" ]; then
  echo "error: no shipped Tk binary at $TK" >&2
  echo "" >&2
  echo "release/ in git has only notes and checksums; the binaries" >&2
  echo "are not committed and no GitHub Release is published yet." >&2
  echo "" >&2
  echo "Options:" >&2
  echo "  1. Download tk-linux / tk-windows.exe / tk-mac.mac from a" >&2
  echo "     GitHub Release (when published) into release/, then" >&2
  echo "     re-run: sh tools/build_no_c.sh" >&2
  echo "  2. Build once with the C bootstrap instead (needs cc):" >&2
  echo "       make bootstrap" >&2
  echo "     That creates build/tk_stage1, the Tk-written driver," >&2
  echo "     which then builds Tk with no C: ./build/tk_stage1 build compiler/driver.tk build/tk" >&2
  exit 1
fi
chmod +x "$TK" 2>/dev/null || true
"$TK" build compiler/driver.tk build/tk
chmod +x build/tk 2>/dev/null || true
./build/tk --version
echo "Tk built by Tk, no C used."
