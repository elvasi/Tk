# Token benchmark

Methodology: equivalent programs in programs/ (Tk script mode, Python, Go,
Rust), outputs verified identical (Tk native, Tk interpreter,
Python; Go/Rust counted only, no go/rustc on the test machine), counted with count.py. count.py prints a regex tokenizer
approximation and, when tiktoken is installed, real BPE counts for
cl100k_base, o200k_base and r50k_base. Python, Go and Rust are idiomatic, not
golfed; Tk uses compact canonical spellings. Report honestly,
including losses and known bugs. See RESULTS.md.

Run: python3 bench/tokens/count.py
With BPE: pip install tiktoken, then the same command.
