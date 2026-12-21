# Tk v0.9.142 — Native traps, short-circuit

- Division/remainder by zero and INT_MIN/-1 trap with
  `Tk runtime error: division by zero`, exit 1 (was SIGFPE).
- String index traps for negative and end-of-string indexes.
  Far out-of-bounds may still read garbage; exact check needs
  length-prefixed strings (full strlen per index made bootstrap
  44s -> 6min, reverted to a fast-path check).
- `&&`/`||` short-circuit in native codegen (was eager evaluation;
  guards like `i<len(s) && s[i]!=10` now actually protect).
- Untyped array locals in scanner/parser annotated `:array`
  (len/index were miscompiled as string operations).
- Bootstrap byte-identical (44s), suites 110/120.
