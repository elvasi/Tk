# Tk v0.9.11 development release

This release starts the v1.0.0 core-foundation work. It does not claim to be Tk 1.0.0.

The main implementation is a Tk-written compact token record layout. Each logical record is 8 bytes: one packed descriptor word and one source-offset word. The descriptor stores token kind, flags and byte length. It uses arithmetic packing to remain expressible in the current Tk language subset.

The v1.0.0 development plan is recorded in `docs/design/V1.0.0_PLAN.md`. The milestone is intentionally limited: no dynamic token array or whole-file scanner exists yet. The next dependencies are indexed byte/string access, dynamic storage and file reading. Actual memory use must be benchmarked once these are implemented.

No new C implementation was added. The C bootstrap and C/GCC native backend are still temporary legacy dependencies.

The full clean build, interpreter regression suite, native regression suite and focused token-layout targets passed in the Linux development environment. Windows/MSYS2 verification is pending.
