# Getting GitHub to recognise Tk

GitHub's language bar is powered by Linguist. It does not know `.tk`
yet, so the bar counts only support files. `.gitattributes` marks
bench, editor, tool and C-bootstrap files vendored, so the bar should
shrink; it cannot show Tk until Linguist adds the language.

We do not map `.tk` to another language (for example Rust), and we do
not set an unknown `linguist-language=Tk`: the bar must not lie.

## Submission checklist

- [x] TextMate grammar: `editors/vscode/syntaxes/tk.tmLanguage.json`
      (TkForge, also usable as the Linguist grammar source)
- [x] Sample files in this repo: `examples/*.tk` (script and
      `fn main` styles), `compiler/*.tk`, `tests/*.tk`
- [x] `.gitattributes`: `*.tk linguist-detectable=true`, support
      files vendored, generated headers marked generated
- [ ] Real usage outside this repo: Linguist generally wants a
      language in use across many public repositories (hundreds of
      users/projects is the usual bar) before adding it
- [ ] Search GitHub for existing `.tk` usage and conflicts
      (`.tk` is also used by Tcl/Tk toolkit files, so Linguist may
      need a classifier/heuristic to tell them apart)
- [ ] Pull request to github/linguist: language entry in
      `languages.yml`, grammar submodule, samples under
      `samples/Tk/`, heuristic if needed, tests passing
- [ ] After merge, wait for GitHub to deploy the new Linguist and
      recalculate this repo; then the bar can show Tk

## Until then

README and docs/PROGRESS.md show the real counted breakdown
(Tk lines versus C). That is the honest number.
