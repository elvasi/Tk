# Tk v0.8.4 — scripting model design

- Added a first-class scripting workflow proposal while retaining Tk as a
  general-purpose language.
- Defined `script`, `app`, `system` and `bare` execution modes and their entry
  behavior.
- Specified top-level source-order execution for future `#mode script`.
- Added automation/glue library boundaries (`fs`, `proc`, `env`, `path`,
  `text`, `net`, `ui`) as proposals, not implemented APIs.
- Defined embedding, capability, cache, performance and acceptance-test goals.
- No compiler/runtime features changed. The compiler remains the v0.7.0 C11
  bootstrap and does not implement script mode or top-level execution.
