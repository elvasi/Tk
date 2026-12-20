# Tk v0.9.2 — Platform Foundation

This release adds a working Tk-written geometry library and defines the architecture and implementation rules for Tk as a general-purpose, self-hosting language and platform.

## Test

```sh
make
make test
make test-native
./build/tk run tests/geom_stdlib.tk
./build/tk build tests/geom_stdlib.tk -o build/geom_stdlib.tke
./build/geom_stdlib.tke
```

## Status

The geometry tests passed in the existing bootstrap interpreter and native backend in the release build environment. The existing regression and native suites also passed. Windows/MSYS2 testing is still required.

This is not a self-hosted release. The C bootstrap and C/GCC native backend remain transitional legacy dependencies. No new compiler feature was implemented in C for this release.
