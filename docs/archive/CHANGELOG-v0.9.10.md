# Tk v0.9.10 changelog

## Added
- `examples/calendar.tk`: Tk-written terminal calendar.
- Gregorian leap-year and month-length calculations.
- Weekday calculation and seven-column month rendering.
- Embedded date regression checks.
- `make calendar` and `make calendar-native` convenience targets.

## Verified
- `tk check examples/calendar.tk`
- `tk run examples/calendar.tk`
- Native `.tke` build and execution
- Full `make test`
- Full `make test-native`

## Limitations
- Terminal only; general GUI framework not implemented.
- Year/month are selected by editing constants in `main()`.
- No general input, file persistence or module loader.
- Compiler remains the temporary C11 bootstrap v0.7.0; native backend still invokes the host C compiler.
