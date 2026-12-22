# Token counts (approximation)

Tokenizer: regex approximation in count.py (identifiers, numbers,
strings, multi-char operators, single punctuation). Not tiktoken yet.
Programs in programs/ are equivalent and outputs verified identical
(Tk native vs Python) for fizzbuzz, primes, stats, word_count.

## Realistic programs (2026-12-22)

| Program | Tk tokens | Python tokens | Tk chars | Python chars |
|---|---:|---:|---:|---:|
| fizzbuzz | 53 | 49 | 110 | 182 |
| primes | 66 | 61 | 147 | 222 |
| stats | 65 | 61 | 126 | 177 |
| word_count | 47 | 43 | 106 | 151 |
| **total** | **231** | **214** | | |

Script mode (2026-12-22): top-level code, inferred locals and
compound assignment cut Tk from 292 to 231 tokens; gap vs Python
+36% -> +7.9%. Outputs verified identical (native, interpreter
and Python). Tk uses fewer characters on all four. Token-saving
claim remains UNPROVEN: near parity on tiny programs, not below.
Next: tiktoken cl100k counts and larger programs where compact
spellings/modules may matter.

## Tiny programs (earlier)

| Program | Tk | Python |
|---|---:|---:|
| hello | 17 | 6 |
| sum | 35 | 19 |
| fib | 52 | 33 |
