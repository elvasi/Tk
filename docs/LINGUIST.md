# Getting GitHub to recognise Tk

GitHub's language bar is powered by Linguist. It does not know `.tk`
yet, so the bar counts only C, Makefile and scripts.

## What exists already

- `.gitattributes` marks `*.tk` as detectable.
- `editors/tk.tmLanguage.json` is a TextMate grammar for Tk syntax
  highlighting (usable in VS Code today).
- The repository itself is a large body of real `.tk` samples:
  compiler, stdlib, examples and tests.

## What Linguist requires for a new language

1. A TextMate grammar (done, above).
2. Sample files (this repository).
3. Real usage across GitHub: Linguist generally wants a language to be
   in use in many public repositories before adding it, so Tk needs
   users and projects outside this repo first.
4. A pull request to github/linguist adding the language, grammar and
   samples.

## Until then

The README badge shows the real counted breakdown. We do not map `.tk`
to another language (for example Rust): that would make the bar lie.

