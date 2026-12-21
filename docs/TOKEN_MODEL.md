# Tk Token Model v1

The token model defines stable token-kind IDs for the future Tk-written lexer.

| ID | Kind |
|---:|---|
| 1 | identifier |
| 2 | integer |
| 3 | float |
| 4 | string |
| 5 | keyword |
| 6 | operator |
| 7 | punctuation |
| 8 | eof |
| 9 | invalid |

ID 0 is reserved for unknown/unclassified values. IDs 1–9 must not be reassigned in v1.

`compiler/token_model.tk` classifies exact registered lexemes. The current registry has 10 keywords, 16 operators and 7 punctuation marks (33 total). Unknown lexemes return kind ID 0.

## Not yet a lexer

This is a token model and lexeme lookup table, not a scanner. It does not process a complete source string, identify identifiers or numbers from arbitrary characters, decode quoted strings, skip comments, or track line/column positions. Those capabilities will be implemented when Tk has the required string and byte-processing primitives.

