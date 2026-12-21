# Tk v0.9.147 — opt/res values

- `some(x)` / `none`, `ok(x)` / `err(x)` constructors
- `is_some/is_none/is_ok/is_err`, `unwrap/unwrap_err`
- Works in native codegen, interpreter, and Tk type checker
  (example: examples/opt_res.tk)
- Representation: tagged pair [tag, payload]. No generic payload
  typing yet; unwrap does not trap on the wrong tag yet.
- Bootstrap byte-identical, suites pass.
