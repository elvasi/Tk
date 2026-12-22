# Tk v0.9.11 — Compact token layout foundation

## Added
- `compiler/token_layout.tk`: a Tk-written compact token-record format.
- Stable token-kind IDs reused from `compiler/token_model.tk`.
- Four flag bits and a 23-bit source-byte length packed into one 32-bit descriptor.
- A separate 32-bit source-byte offset, producing an 8-byte logical token record.
- Descriptor decoding, field validation, source-span validation and storage-size overflow checks.
- Interpreter and native `.tke` regression coverage through `make test` and `make test-native`.

## Design
The descriptor is packed with ordinary integer arithmetic, so this milestone does not require bitwise operators. Token lexemes are represented by offsets and lengths into the original source, rather than copied strings.

## Limitations
This is a storage-format foundation, not a token allocator or whole-file lexer. Tk still lacks dynamic arrays, indexed byte buffers and source-file I/O. No actual RAM reduction is claimed until these facilities exist and can be benchmarked.

## Bootstrap status
No C source was modified and no new C feature was implemented. The legacy C11 bootstrap and C/GCC native backend remain temporary dependencies. Tk is not self-hosted.
