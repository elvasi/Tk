# Tk standard library

The standard library is written in Tk source (`.tk`). Keep each module
small, deterministic and independently testable. Public functions use one
canonical name; do not add aliases that perform the same operation.

Import a module with a relative `use` path from a script body or
a typed program:

```tk
use "../stdlib/json.tk"

doc = json_object1("ready", json_bool_text(true))
out(doc)
```

## Modules

- `math.tk`: signed 64-bit integer helpers (abs/min/max/clamp, gcd,
  lcm, pow, factorial, fib, prime, sqrt, digit helpers, average)
  plus f64 abs/min/max/clamp. `examples/stdlib_math.tk`.
- `json.tk`: JSON stage 1 — build objects/arrays with escaping,
  read flat int/string/bool fields back. Nested values, floats and
  unicode escapes are later stages. `examples/json.tk`.
- `collections.tk`: collections stage 1 — list sum/min/max/sort
  (bottom-up merge sort, O(n log n), no recursion)/reverse/unique/
  join, stack, queue, sorted integer set. Functions return new
  arrays. `examples/collections.tk`.
- `csv.tk`: CSV stage 1 — parse/join one record per line, quoted
  fields with commas and doubled quotes, empty fields kept.
  Embedded newlines in quoted fields are a later stage.
  `examples/csv.tk`.
- `path.tk`: path stage 1 — join/dir/base/ext/stem as pure string
  helpers; both `/` and `\` separators parse, joining keeps the
  left-hand separator style. `examples/path.tk`.
- `hex.tk`: hex stage 1 — lowercase encode of bytes/text,
  decode upper or lower case, invalid input returns an empty
  array. `examples/hex.tk`.
- `heap.tk`: heap stage 1 — integer min-heap priority queue,
  push/pop O(log n), peek smallest. `examples/heap.tk`.
- `random.tk`: random stage 1 — deterministic seeded generator
  (LCG, modulus 2^31), range values and shuffle. Same seed, same
  sequence everywhere. Not cryptographic. `examples/random.tk`.
- `time.tk`: time/date stage 1 — Gregorian calendar maths, weekday,
  day-of-year, days between dates, date/clock formatting. No clock
  builtin yet; callers supply values. `examples/time.tk`.
- `text.tk`: text stage 1 — ASCII upper/lower, trim, repeat,
  pad left/right, count, replace, split into string arrays.
  `examples/text.tk`.
- `canvas.tk`: terminal canvas (graphics stage 1): frame, filled
  rectangle, line, palette rendering; `examples/canvas_game.tk`
  bounces a ball and collects stars. No window or colour yet.
- `framebuffer.tk`: graphics stage 2: RGB888 pixel buffer, rect/line,
  checksum, binary PPM (P6) export (`examples/framebuffer.tk` writes
  `build/frame.ppm`). No window yet; a platform backend will blit it.
- `http.tk`: HTTP stages 1-2: request-line parsing, routing, exact
  response generation, served over Linux/Windows `net.*` socket builtins
  (`examples/http_socket_server.tk`, `make socket-test`). No TLS yet.
- `tensor.tk`: tensor stages 1-2: dense integer and f64 matrices,
  add, scale, matmul, transpose (`examples/tensor_f64.tk`). Float
  arrays (`array_f64`) work native and in the interpreter. No GPU yet.
- `bitops.tk`: portable unsigned 32-bit bit operations in Tk
  arithmetic, plus signed 64-bit operations via two 32-bit limbs.
  Core uses native bitwise operators where available.
- `bytecell.tk`, `u128.tk`, `utf8_stream.tk`: byte cell, 128-bit
  integer and UTF-8 stream helpers with self-tests in `tk suite`.
- `base64.tk`: Base64 stage 1 — RFC 4648 encode (byte array or
  text) and decode (byte array or text). Invalid length,
  character or padding returns an empty array; whitespace in
  encoded text is not skipped yet. `examples/base64.tk`.

## Known quirks

- Reserved names include `stack`, `queue`, `heap`, `target`, `total`,
  `error` and `data`; rename variables that collide.
- An imported library `fn main` self-test does not shadow the entry
  file main in the interpreter (last main wins).
