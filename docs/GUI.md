# Tk GUI — experimental v0.4 foundation

## Current implementation

The first GUI backend exposes one built-in function:

```text
gui.calculator()
```

It opens a native Windows window and runs a Win32 message loop. The demo supports digits, decimal point, addition, subtraction, multiplication, division, clear, backspace and equals.

## Current limitations

- Windows backend only.
- The GUI is a built-in demonstration, not yet a general Tk GUI API.
- Tk code cannot yet declare custom windows, controls, layouts, event callbacks or styling.
- The compiler executable remains a console application; invoking `tk run` from a terminal leaves the terminal open.
- Linux and macOS backends are not yet implemented.

## Next GUI milestones

1. General window and widget declarations in Tk.
2. Event callbacks and application event loop exposed to Tk.
3. Layout, sizing, keyboard and accessibility APIs.
4. Linux and macOS native backends with the same Tk GUI interface.
5. Native `.tke` application build and packaging.
