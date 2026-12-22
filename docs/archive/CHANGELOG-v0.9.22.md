# Tk v0.9.22 — Loop Control Semantics Model

- Added Tk-written loop state transitions for active, break, continue and completion.
- Added half-open and inclusive-style range membership primitives with positive/negative steps.
- Zero step is rejected.
- Does not add `for`, `break` or `continue` syntax to the active parser/runtime.
