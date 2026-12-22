# Token counts

Programs in programs/ are equivalent Tk (script mode) and Python.
Outputs verified identical on 2026-12-22 for all nine programs:
Tk native, Tk interpreter and Python all match, tk check clean.
Counted with count.py: regex approximation always, plus real BPE
tokenizers via tiktoken when installed (pip install tiktoken).

## Nine realistic programs (2026-12-22)

| Tokenizer | Tk | Python | Tk fewer |
|---|---:|---:|---:|
| cl100k_base (GPT-4) | 538 | 654 | 17.7% |
| o200k_base (GPT-4o) | 538 | 654 | 17.7% |
| r50k_base (GPT-2/3) | 635 | 876 | 27.5% |
| regex approximation | 503 | 547 | 8.0% |

Tk wins every program under every tokenizer. Per program, cl100k:

| Program | Tk | Python |
|---|---:|---:|
| binary_search | 89 | 112 |
| bubble_sort | 75 | 79 |
| collatz | 44 | 57 |
| fib_temps | 53 | 64 |
| fizzbuzz | 51 | 63 |
| grades | 71 | 90 |
| primes | 59 | 71 |
| stats | 56 | 68 |
| word_count | 40 | 50 |
| **total** | **538** | **654** |

History: script mode (top-level code, inferred locals, compound
assignment) cut the first four programs from 292 to 231 regex
tokens; bare assignment, untyped fn, elif and indentation blocks
cut them to 189 vs Python 214. Five more programs (bubble_sort,
collatz, binary_search, grades, fib_temps) and tiktoken counts
were then added, giving the table above.

Honest limits: nine small programs, Python idiomatic but not
golfed, Tk script-mode surface syntax. Larger programs, other
languages (Go, Rust) and non-OpenAI tokenizers still needed before
claiming a general token win. Known script-mode bug found while
adding programs: indentation whl inside an untyped fn, and a
recursive untyped fn followed by top-level code, fail to build;
the bench programs avoid those shapes, they are not hidden.

## Tiny programs (earlier, fn main style)

| Program | Tk | Python |
|---|---:|---:|
| hello | 17 | 6 |
| sum | 35 | 19 |
| fib | 52 | 33 |
