# Tk grammar status

The normative proposed Tk 1.0 grammar is `spec/TK-1.0.ebnf`. Its keyword spellings are defined by `vocab/core.tkv`; `compiler/front_end_tables.tk` is the single executable lexeme-ID registry. Token kind numbers are separately defined by `compiler/token_model.tk` and do not classify lexemes.

Canonical compact forms include `els`, `whl`, `ret`, `brk`, `cnt`, `stc`, `enm`, `mtc`, and `typ`. Long aliases such as `else`, `while`, `return`, `struct`, `enum`, and `match` are not Tk 1.0 canonical spellings. They are still accepted today as legacy aliases (the compiler and tests use `return` heavily), so canonicalising examples and stdlib to `ret` is done, but rejecting `return` is not: that waits for a compiler/test migration.

**Important:** the current C bootstrap parser is still a legacy subset. It does not yet consume this complete grammar or all compact spellings. A synchronized grammar specification must not be mistaken for active compiler support.

