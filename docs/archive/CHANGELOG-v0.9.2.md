# Tk v0.9.2

## Added
- Tk-written `stdlib/geom.tk` with integer geometry helpers useful for UI layout, graphics and 2D applications.
- Interpreter and native tests for rectangle bounds, half-open hit testing, overlap, interpolation, grid positions and aspect ratios.
- Platform architecture covering scripting, desktop UI, web frontend/backend, graphics, games, databases, networking, AI, embedded targets and OS development.
- Explicit implementation rules enforcing Tk-only feature development and honest bootstrap status.

## Not implemented in this release
- New compiler syntax, dynamic arrays, maps, byte buffers, file APIs or module loading.
- GUI renderer, web browser runtime, HTTP server, GPU backend or OS kernel.
- Tk self-hosting or direct machine-code generation.

The existing compiler and backend are unchanged from v0.9.1.
