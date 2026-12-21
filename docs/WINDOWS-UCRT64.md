# Building and running Tk on Windows (MSYS2 UCRT64)

This is the supported Windows development route for the current bootstrap.
It produces a Windows `build/tk.exe` and exercises the interpreter plus the
current generated-native `.tke` test programs.

## 1. Install the toolchain

Install MSYS2, open **MSYS2 UCRT64**, then run:

```sh
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc make zip
```

If the first update asks you to close the terminal, reopen UCRT64 and repeat
until package updates finish.

## 2. Build and test

From the Tk project root in the UCRT64 terminal:

```sh
bash tools/windows-ucrt64.sh
```

The script checks that it is running in UCRT64, builds `build/tk.exe`, runs
`make test` and `make test-native`, then creates a runnable source package under
`dist/` (and a ZIP if `zip` is installed).

## 3. Use Tk from PowerShell

After building, from the project root:

```powershell
.\tools\tk.ps1 --version
.\tools\tk.ps1 check examples/hello.tk
.\tools\tk.ps1 run examples/hello.tk
```

PowerShell may block local scripts by policy. If so, use
`powershell -ExecutionPolicy Bypass -File .\tools\tk.ps1 --version`.

## 4. Build and launch a native `.tke`

Native builds currently require UCRT64 GCC on `PATH`:

```powershell
.\tools\tk.ps1 build examples/hello.tk -o build/hello.tke
powershell -ExecutionPolicy Bypass -File .\tools\run-tke.ps1 build/hello.tke
```

The `.tke` output is a Windows native executable generated through temporary C
source and GCC. The PowerShell launcher uses an explicit executable path rather
than relying on `.tke` being listed in `PATHEXT`.

## Current limitations

- This is a Windows/MSYS2 development build, not a zero-dependency Windows SDK.
- The compiler is still the C11 bootstrap; the Tk-written self-hosting frontend
  is an early bounded prototype and does not compile Tk source by itself.
- Native `.tke` generation still invokes GCC and emits temporary C.
- The Windows test script must be run on an actual Windows UCRT64 installation;
  Linux test results do not count as Windows verification.

