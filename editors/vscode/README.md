# TkForge
Tk editor support for VS Code.

- Syntax highlighting, bracket matching, snippets (main/for/fn)
- Commands: TkForge Run / Build / Check current .tk file
- Diagnostics stage 1: runs `tk check` on open/save and shows
  type errors in the editor (anchored to the named function;
  tk check has no line numbers yet). Set `tkforge.tkPath` if
  `tk` is not on PATH.

Install: copy this folder to ~/.vscode/extensions/tkforge-0.2.0
and restart VS Code. Not yet on the Marketplace; no autocomplete
(language server stage 2) yet.
