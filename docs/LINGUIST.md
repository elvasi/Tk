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

## Usage evidence in this repo (counted 2026-12-22)

- 12,475 lines of Tk in 127 `.tk` files; compiler 8,132 lines
- 20 examples, 51 tests, samples in `samples/`
- Self-hosting: Tk compiles Tk, bootstrap stage1 == stage2
- Token bench: Tk 538 vs Python 654 vs Rust 864 vs Go 906
  (9 programs, tiktoken cl100k)
- This is one repo, one author: it does not yet meet Linguist's
  outside-usage bar. Do not submit claiming otherwise.

## Exact pull-request steps (when usage bar is met)

1. Fork github/linguist, create branch `add-tk`.
2. Add grammar as submodule under `vendor/grammars/` pointing to
   a repo containing `tk.tmLanguage.json` (scope `source.tk`),
   or follow current Linguist grammar instructions in CONTRIBUTING.
3. Add entry to `lib/linguist/languages.yml`:
   `Tk: type: programming, extensions: [.tk], tm_scope: source.tk`,
   colour chosen not colliding with Tcl.
4. Copy `samples/*.tk` to `samples/Tk/` in linguist repo.
5. Add heuristic in `lib/linguist/heuristics.yml` for `.tk`:
   Tk (this language) if file matches `fn main`, `->i32`,
   `out(`, `stc`, `enm`, `mtc`, `elif`, `whl`; Tcl/Tk if it
   matches `proc`, `set`, `pack`, `wm`, `button`.
6. Run linguist tests: `script/bootstrap`, `bundle exec rake test`,
   fix sample/classifier failures.
7. Open PR with usage evidence: links to public repos using Tk
   by different authors, search results for `.tk` files.
8. After merge + GitHub deploy, this repo recalculates and the
   bar can show Tk. Until then vendored marking keeps support
   files from pretending to be the project language.
