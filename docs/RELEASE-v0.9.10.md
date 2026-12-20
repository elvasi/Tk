# Tk v0.9.10

A small application-validation release. The main new artifact is a Gregorian terminal calendar implemented in `.tk` source.

## Run

```sh
./build/tk run examples/calendar.tk
```

## Build native

```sh
./build/tk build examples/calendar.tk -o build/calendar.tke
./build/calendar.tke
```

On Windows/MSYS2, use `./build/tk.exe` instead of `./build/tk`.
