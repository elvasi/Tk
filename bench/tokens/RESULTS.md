# Token counts

Programs in programs/ are equivalent Tk (script mode), Python, Go
and Rust. Outputs verified identical on 2026-12-22 for all nine
programs: Tk native, Tk interpreter and Python all match, tk check
clean. Go and Rust versions are idiomatic equivalents written to
produce the same output, but go/rustc were not available on the
test machine, so they were counted, not compiled or run.
Counted with count.py: regex approximation always, plus real BPE
tokenizers via tiktoken when installed (pip install tiktoken).

## Nine realistic programs (2026-12-22)

| Tokenizer | Tk | Python | Go | Rust |
|---|---:|---:|---:|---:|
| cl100k_base (GPT-4) | 538 | 654 | 906 | 864 |
| o200k_base (GPT-4o) | 538 | 654 | 906 | 864 |
| r50k_base (GPT-2/3) | 635 | 876 | 1175 | 1563 |
| regex approximation | 503 | 547 | 790 | 770 |

cl100k: Tk 17.7% fewer than Python, 40.6% fewer than Go,
37.7% fewer than Rust.

Tk wins every program under every tokenizer. Per program, cl100k:

| Program | Tk | Python | Go | Rust |
|---|---:|---:|---:|---:|
| binary_search | 89 | 112 | 144 | 146 |
| bubble_sort | 75 | 79 | 119 | 96 |
| collatz | 44 | 57 | 72 | 76 |
| fib_temps | 53 | 64 | 91 | 94 |
| fizzbuzz | 51 | 63 | 93 | 77 |
| grades | 71 | 90 | 118 | 118 |
| primes | 59 | 71 | 102 | 96 |
| stats | 56 | 68 | 95 | 91 |
| word_count | 40 | 50 | 72 | 70 |
| **total** | **538** | **654** | **906** | **864** |

History: script mode (top-level code, inferred locals, compound
assignment) cut the first four programs from 292 to 231 regex
tokens; bare assignment, untyped fn, elif and indentation blocks
cut them to 189 vs Python 214. Five more programs (bubble_sort,
collatz, binary_search, grades, fib_temps) and tiktoken counts
were then added, giving the table above.

Honest limits: nine small programs, Python/Go/Rust idiomatic but
not golfed, Tk script-mode surface syntax, Go/Rust counted but not
compiled or run (no go/rustc on the test machine). Larger programs
and non-OpenAI tokenizers still needed before claiming a general
token win. The script-mode bugs found while adding programs
(indentation whl inside an untyped fn, recursive untyped fn
followed by top-level code) are fixed: body detection now runs on
the preprocessed text, verified native, interpreter and check.

## Tiny programs (earlier, fn main style)

| Program | Tk | Python |
|---|---:|---:|
| hello | 17 | 6 |
| sum | 35 | 19 |
| fib | 52 | 33 |
