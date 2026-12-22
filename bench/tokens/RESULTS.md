# Token counts (approximation)

Tokenizer: regex approximation in count.py (identifiers, numbers,
strings, multi-char operators, single punctuation). Not tiktoken yet.
Programs in programs/ are equivalent and outputs verified identical
(Tk native vs Python) for fizzbuzz, primes, stats, word_count.

## Realistic programs (2026-12-22)

| Program | Tk tokens | Python tokens | Tk chars | Python chars |
|---|---:|---:|---:|---:|
| fizzbuzz | 63 | 49 | 138 | 182 |
| primes | 79 | 61 | 182 | 222 |
| stats | 82 | 61 | 178 | 177 |
| word_count | 68 | 43 | 163 | 151 |
| **total** | **292** | **214** | | |

Tk uses MORE tokens (+36%) on these programs, mainly fn main,
type annotations, braces and ret. Tk uses fewer characters on
fizzbuzz/primes. Token-saving claim remains UNPROVEN.
Next: tiktoken cl100k counts and larger programs where compact
spellings/modules may matter.

## Tiny programs (earlier)

| Program | Tk | Python |
|---|---:|---:|
| hello | 17 | 6 |
| sum | 35 | 19 |
| fib | 52 | 33 |
