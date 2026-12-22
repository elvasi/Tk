import re, pathlib
TOKEN = re.compile(r'"[^"]*"|\w+|->|==|!=|<=|>=|&&|\|\||\.\.|\S')
base = pathlib.Path(__file__).parent / "programs"
print("| Program | Tk tokens | Python tokens | Tk chars | Python chars |")
print("|---|---:|---:|---:|---:|")
tt = tp = 0
for tk in sorted(base.glob("*.tk")):
    py = tk.with_suffix(".py")
    a, b = tk.read_text(), py.read_text()
    na, nb = len(TOKEN.findall(a)), len(TOKEN.findall(b))
    tt += na; tp += nb
    print(f"| {tk.stem} | {na} | {nb} | {len(a)} | {len(b)} |")
print(f"| **total** | **{tt}** | **{tp}** | | |")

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
        print("| Program | Tk | Python |")
        print("|---|---:|---:|")
        tt = tp = 0
        for tk in sorted(base.glob("*.tk")):
            py = tk.with_suffix(".py")
            na = len(enc.encode(tk.read_text()))
            nb = len(enc.encode(py.read_text()))
            tt += na; tp += nb
            print(f"| {tk.stem} | {na} | {nb} |")
        pct = 100.0 * (tp - tt) / tp
        print(f"| **total** | **{tt}** | **{tp}** | Tk {pct:.1f}% fewer |")
