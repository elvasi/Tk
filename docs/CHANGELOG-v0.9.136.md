# Tk v0.9.136 — env/input

- `env("NAME")` returns the environment variable or "" — all backends.
  Native codegen scans envp on the initial stack.
- `input()` reads stdin — all backends.
- Bootstrap still byte-identical (stage1 == stage2).
