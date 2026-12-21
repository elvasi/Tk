# Tk v0.9.114 — module loading

Independence step: Tk files can now import other Tk files instead of copying
code.

```tk
use "module_helper.tk"
use "../compiler/file_scanner.tk"
```

- `use "relative/path.tk"` resolves relative to the importing file.
- Imports are transitive, each file loads once, and cycles are errors
  (`TK-M001` with the import chain).
- Imported `main()` is skipped, so self-test files like
  `compiler/file_scanner.tk` can be reused as modules.
- Works in `tk check`, `tk run`, `tk ast`, and native `tk build`.
- Regression test `tests/module_main.tk` imports a helper, a nested deep
  module, and the Tk-written scanner itself, in both interpreter and native
  runs. Missing-module and cycle cases are checked as failures.

Limits: no namespaces (imported function names share one space, duplicates
are type errors), no package manager, no visibility/`export` rules yet.
