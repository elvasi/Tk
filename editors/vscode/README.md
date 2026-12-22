# TkForge
Tk editor support for VS Code. Version 0.3.0.

- Syntax highlighting (incl. script mode: `elif`, indentation),
  bracket matching, snippets (script/main/for/fn/elif)
- Commands: TkForge Run / Build / Check current .tk file
  (command palette, only in .tk editors)
- Diagnostics stage 1: runs `tk check` on open/save and shows
  type errors in the editor (anchored to the named function;
  tk check has no line numbers yet). Set `tkforge.tkPath` if
  `tk` is not on PATH — Run/Build/Check all use that path.
  If the driver cannot be started, a warning diagnostic says so.

## Install
Option A (.vsix): build it, then in VS Code
Extensions → `...` → Install from VSIX… → pick the file.

    cd editors/vscode && ./build-vsix.sh   # makes tkforge-0.3.0.vsix
    code --install-extension tkforge-0.3.0.vsix   # or GUI above

Option B (folder): copy this folder to
`~/.vscode/extensions/tkforge-0.3.0` and restart VS Code.

Then open a `.tk` file, set `tkforge.tkPath` to your tk driver
(e.g. `tk.exe` on Windows) if `tk` is not on PATH, and run
"TkForge: Run current .tk file" from the command palette.

## Test (Linux, headless)
No VS Code GUI needed: the test mocks the `vscode` module and
uses the real tk driver for diagnostics.

    node editors/vscode/test/headless.test.js
    # TK_BIN=/path/to/tk node editors/vscode/test/headless.test.js

Covers activate/commands, run/build terminal quoting (spaces and
apostrophes in paths), check diagnostics on good/bad files,
open/save handlers, missing-driver warning, deactivate.
Verified on Linux 2026-12-22. Not yet tested inside the real
VS Code GUI or on Windows; no autocomplete (language server
stage 2) yet, not on the Marketplace.
