# Tk v0.9.129 — strings in native codegen

Native codegen now embeds string literal data in the ELF, loads it
with RIP-relative lea, prints strings with out(str), and supports
len(str) and str[i] byte indexing.

Proof ELF prints: 45, 55, 42, "Tk strings work", 15 (len), 84
(msg[0] = 'T'), 1. Same in interpreter and native paths.

Next: arrays in native codegen, then bootstrap test.
