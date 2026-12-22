# Token benchmark

Methodology: equivalent programs in programs/ (Tk script mode +
Python), outputs verified identical (Tk native, Tk interpreter,
Python), counted with count.py. count.py prints a regex tokenizer
approximation and, when tiktoken is installed, real BPE counts for
cl100k_base, o200k_base and r50k_base. Python is idiomatic, not
golfed; Tk uses compact canonical spellings. Report honestly,
including losses and known bugs. See RESULTS.md.

Run: python3 bench/tokens/count.py
With BPE: pip install tiktoken, then the same command.
