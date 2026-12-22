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
