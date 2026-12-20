# v0.9.99

- Added a Tk-written x86-64 instruction encoder for `mov eax, imm32; ret`.
- Added byte extraction, encoding validation and bounds checks.
- Added interpreter and generated-native regression execution to the Makefile.
- Updated project status, README and self-hosting progress documentation.

Limitations: the encoder handles one instruction sequence and non-negative i32 immediates only. It does not yet lower Tk programs, emit PE/COFF files, write output files, or replace the C bootstrap. `make test-native` still uses the legacy generated-C backend and `cc`.
