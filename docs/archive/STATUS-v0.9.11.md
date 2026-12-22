# Tk v0.9.11 status

## Implemented and tested in Tk source
- Incremental byte-stream lexer state machine.
- Stable token-kind model.
- Compact token descriptor packing and decoding.
- Source offset/length span validation.
- Token storage-size overflow calculation.

## Still missing
- Whole-file source reading and scanning.
- Dynamic token-array allocation.
- Indexed UTF-8 string/byte-buffer operations.
- Complete parser and semantic analysis in Tk.
- Typed intermediate representation and optimizer.
- Tk-owned native code generator.
- Self-hosted compiler.
- General UI, web, GPU, AI and OS frameworks.

## Verified in development environment
- `make`.
- `./build/tk run compiler/token_layout.tk`.
- Native build and execution of `compiler/token_layout.tk`.
- Full `make test` and `make test-native` passed in the Linux development environment; focused `make token-layout` and `make token-layout-native` targets also passed.

Windows/MSYS2 verification is pending user testing. The compiler remains the legacy C11 bootstrap v0.7.0 and native builds still use temporary C generation plus the host compiler.
