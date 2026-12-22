# Tk v0.9.10 release status

The release adds one application written in Tk: `examples/calendar.tk`. It exercises functions, typed parameters/returns, immutable and mutable locals, nested conditionals, loops, integer arithmetic, modulo and console output.

The date tests cover Gregorian leap-year exceptions and known weekday anchors. The program was executed successfully by both the interpreter and a generated native `.tke` executable. Full interpreter and native regression suites passed in the Linux build environment.

This does not mean Tk has a GUI framework, user input, filesystem persistence, module loading, a self-hosted compiler or a Tk-owned native code generator. Windows/MSYS2 validation is still required.
