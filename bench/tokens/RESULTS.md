# Token counts (approximation)

Tokenizer: regex approximation in count.py (identifiers, numbers,
strings, multi-char operators, single punctuation). Not tiktoken yet.
Programs in programs/ are equivalent and outputs verified identical
(Tk native vs Python) for fizzbuzz, primes, stats, word_count.

## Realistic programs (2026-12-22)

| Program | Tk tokens | Python tokens | Tk chars | Python chars |
|---|---:|---:|---:|---:|
| fizzbuzz | 41 | 49 | 113 | 182 |
| primes | 49 | 61 | 128 | 222 |
| stats | 58 | 61 | 112 | 177 |
| word_count | 41 | 43 | 96 | 151 |
| **total** | **189** | **214** | | |

Script mode (2026-12-22): top-level code, inferred locals and
compound assignment cut Tk from 292 to 231 tokens. Then bare
assignment (c=0), untyped fn signatures (fn prime(n), return type
inferred), elif, and indentation blocks (no braces, Python style)
cut it to 189 vs Python 214: Tk uses 11.7% fewer tokens on these
four programs under the regex tokenizer. Outputs verified
identical (native, interpreter and Python), tk check clean.
Honest limit: regex tokenizer approximation, four small programs;
tiktoken cl100k counts and larger programs still needed before
claiming a general token win.

## Tiny programs (earlier)

| Program | Tk | Python |
|---|---:|---:|
| hello | 17 | 6 |
| sum | 35 | 19 |
| fib | 52 | 33 |
