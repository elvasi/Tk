import re, pathlib
TOKEN = re.compile(r'"[^"]*"|\w+|->|==|!=|<=|>=|&&|\|\||\.\.|\S')
base = pathlib.Path(__file__).parent / "programs"
LANGS = [("Tk", ".tk"), ("Python", ".py"), ("Go", ".go"), ("Rust", ".rs")]
stems = sorted(p.stem for p in base.glob("*.tk"))

def table(count):
    totals = [0] * len(LANGS)
    print("| Program | " + " | ".join(name for name, _ in LANGS) + " |")
    print("|---|" + "---:|" * len(LANGS))
    for stem in stems:
        row = []
        for k, (_, ext) in enumerate(LANGS):
            n = count((base / (stem + ext)).read_text())
            totals[k] += n
            row.append(str(n))
        print(f"| {stem} | " + " | ".join(row) + " |")
    print("| **total** | " + " | ".join(f"**{t}**" for t in totals) + " |")
    for k in range(1, len(LANGS)):
        pct = 100.0 * (totals[k] - totals[0]) / totals[k]
        print(f"Tk vs {LANGS[k][0]}: {pct:.1f}% fewer")
    return totals

print("regex approximation:")
table(lambda text: len(TOKEN.findall(text)))

# Real BPE tokenizers when tiktoken is installed (pip install tiktoken).
# cl100k_base = GPT-4 family, o200k_base = GPT-4o family,
# r50k_base = GPT-2/GPT-3 family. Without tiktoken this section is
# skipped and only the regex approximation above is printed.
try:
    import tiktoken
except ImportError:
    print("\ntiktoken not installed: BPE counts skipped")
else:
    for name in ("cl100k_base", "o200k_base", "r50k_base"):
        enc = tiktoken.get_encoding(name)
        print(f"\n{name}:")
        table(lambda text, enc=enc: len(enc.encode(text)))
