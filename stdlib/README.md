# Tk standard library

The standard library is being built in Tk source (`.tk`). Keep each module
small, deterministic and independently testable. Public functions use one
canonical name; do not add aliases that perform the same operation.

## Current source modules

- `math.tk`: signed 64-bit integer helpers.

## Current limitation

The bootstrap compiler currently skips `use` declarations and cannot resolve
separate modules. Until module loading and linking are implemented, tests
include the relevant source functions directly. This duplication is a
temporary test arrangement, not the intended module architecture.

- `bitops.tk`: portable unsigned 32-bit bit operations implemented entirely in
  Tk arithmetic. It provides bitwise combinations, shifts, bit tests and
  mutation, population count, bit-field extraction/replacement, rotations, bit scans,
  parity and bit reversal. It also exposes signed 64-bit AND/OR/XOR/NOT, bit tests, population count and set/clear/toggle via two 32-bit limbs. This is a
  correctness-oriented fallback; native operator lowering is not implemented.


- `canvas.tk`: terminal canvas (graphics stage 1): frame, filled
  rectangle, line, palette rendering; `examples/canvas_game.tk`
  bounces a ball and collects stars. No window or colour yet.
- `http.tk`: HTTP stages 1-2: request-line parsing, routing, exact
  response generation, served over Linux/Windows `net.*` socket builtins
  (`examples/http_socket_server.tk`, `make socket-test`). No TLS yet.
- `tensor.tk`: tensor stages 1-2: dense integer and f64 matrices,
  add, scale, matmul, transpose (`examples/tensor_f64.tk`). Float
  arrays (`array_f64`) work native and in the interpreter. No GPU yet.

- `framebuffer.tk`: graphics stage 2: RGB888 pixel buffer, rect/line,
  checksum, binary PPM (P6) export (`examples/framebuffer.tk` writes
  `build/frame.ppm`). No window yet; a platform backend will blit it.
