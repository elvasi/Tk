# Tk v0.9.1 — Core Runtime Specification

Status: **specification milestone; runtime APIs are not implemented yet**.

This document is the contract for the next implementation steps. A feature is
implemented only when the parser/type checker, runtime or native lowering,
diagnostics, tests, and documented behavior all agree.

## Design constraints

- Tk source and Tk standard-library code are the public interface.
- The C11 bootstrap is a temporary host used to execute the current language;
  it must not become the permanent implementation language.
- No API may be advertised as working merely because its name is reserved or
  appears in this specification.
- App mode uses safe, bounds-checked containers and deterministic cleanup.
  System/bare modes may later expose explicit allocation and raw memory behind
  explicit unsafe boundaries.
- Errors are explicit. Failed I/O, allocation, parsing, and lookup must not
  silently return fabricated data.
- Resource limits and capability checks apply before external side effects.

## 1. Strings

Required semantic model:

- `str` is immutable UTF-8 text.
- `bytes` is arbitrary binary data and is not implicitly decoded as text.
- `len(s)` returns the UTF-8 byte length; `chars(s)` returns Unicode scalar
  count. These meanings must not be conflated.
- `s.at(i)` returns `option<char>` by Unicode scalar index.
- `s.slice(a,b)` uses a documented half-open range and rejects invalid UTF-8
  boundaries rather than splitting a code point.
- `s.find(part)` returns `option<i64>`; `s.eq(other)` compares exact contents.
- Concatenation must check length overflow and allocation failure.

Proposed API shape (not accepted by v0.7.0):

```tk
let s = "Tk"
let n = s.len()
let upper = s.to_upper()
let part = s.slice(0, 1)
```

The initial implementation should prioritize byte length, equality, append,
find, and slicing. Unicode case conversion can follow a versioned Unicode
policy; it must not be improvised per platform.

## 2. Bytes

`bytes` stores an explicit length and capacity, may contain zero bytes, and
never has implicit string semantics. Required operations: `len`, `cap`, indexed
read/write with bounds checks, append, slice, compare, and conversion to/from
UTF-8 `str` with validation. File and network APIs operate on bytes first.

## 3. Dynamic arrays

Proposed type: `arr<T>`. Required invariants:

- `0 <= len <= cap` at all times.
- `get(i)` returns `option<T>`; `set(i,v)` rejects out-of-range indices.
- `push(v)` grows capacity geometrically with checked arithmetic.
- `pop()` returns `option<T>` and leaves the array valid when empty.
- Growth failure leaves the original array unchanged.
- Element destruction occurs exactly once; copying/moving follows the type's
  ownership rules.
- Iteration order is insertion order.

Initial growth policy: capacity 0 grows to 8, then doubles, subject to overflow
and allocator limits. This is a starting policy to benchmark, not an ABI promise.

## 4. Maps and hash tables

Proposed type: `map<K,V>`. First implementation targets `str` and integer keys.
Required operations: `get`, `set`, `remove`, `has`, `len`, `clear`, iteration.

Requirements:

- Hash equality is always confirmed by key equality; hashes are not identities.
- Collision handling is deterministic and tested with deliberately colliding
  keys.
- Rehashing preserves all live entries and is failure-atomic.
- Iteration order is explicitly unspecified in v1 unless an ordered map is
  requested.
- String hashing uses a documented algorithm and a per-process seed where
  hostile-input denial of service is relevant.

Compiler symbol tables should use interned identifiers and a dedicated symbol
map, not repeatedly compare full source strings.

## 5. File APIs

Proposed namespace: `fs`. File handles are owned resources and must close on
scope exit. Initial APIs:

```tk
let data = fs.read_bytes(path)
fs.write_bytes(path, data)
let txt = fs.read_text(path)
fs.write_text(path, txt)
let info = fs.stat(path)
fs.exists(path)
fs.remove(path)
```

All fallible operations return `result<T, FsErr>`. Text reads validate UTF-8.
Writes should use a temporary sibling file plus atomic replacement where the
host filesystem supports it. `remove` and writes require explicit capabilities.
Paths are normalized and checked against granted roots; importing a module
must not grant additional filesystem permissions.

## 6. Modules

`use` must become a real resolver, not a parser keyword that is skipped.

Resolution order is deterministic: project source root, declared dependency
roots, then standard library. The resolver rejects path traversal, duplicate
module identities, ambiguous names, cycles that violate initialization rules,
and version mismatches. Module interfaces are type-checked before codegen.

A module is compiled once per build graph. Cache keys include source content
hash, compiler version, target, feature flags, and dependency interface hashes.
Cache corruption must cause a safe rebuild, never execution of untrusted data.

## 7. Compiler foundations in Tk

Port in dependency order:

1. Source buffer and UTF-8/byte cursor.
2. Lexer producing `arr<Token>` with source spans.
3. Parser producing arena-owned AST nodes.
4. Symbol interning and scoped symbol maps.
5. Type checker and structured diagnostics.
6. Typed IR and deterministic serializer.
7. Module graph and incremental build cache.
8. Backend interface and native target implementation.

The first self-hosting gate is not “compiler source exists in Tk”. It is a
Tk-written lexer and parser that can compile and test itself against the same
conformance corpus as the bootstrap. The next gate is a Tk-built compiler
binary that reproduces the bootstrap's outputs for the supported subset.

## Acceptance gates

A feature cannot be marked implemented until it has:

- grammar/API specification and type rules;
- interpreter behavior and native behavior (or a documented target limit);
- success, failure, boundary, and resource-exhaustion tests;
- deterministic diagnostics with source locations;
- benchmark coverage and baseline numbers;
- Windows and Linux test results where those targets are claimed.

