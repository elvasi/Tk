# Tk v0.9.100 — two-chunk x86-64 instruction encoding

## Added

- Extended `compiler/win64_codegen.tk` with an encoder for the 11-byte x86-64 sequence `mov eax, lhs; add eax, rhs; ret`.
- Split the byte stream into two packed chunks (6 + 5 bytes). Each chunk is below 2^48, avoiding the legacy evaluator's integer precision hazards above 2^53.
- Added checked byte extraction across both chunks and validation for opcode positions, immediate values, invalid negative inputs, and out-of-range indices.

## Verification

- Interpreter regression: PASS.
- Generated-native regression: pending full `make test-native` in this checkpoint.
- Windows physical execution: NOT VERIFIED.

## Limitations

This is not a general code generator. There is no IR, register allocator, PE/COFF writer, executable file writer, executable memory loader, or independent Windows runtime. The active compiler remains the C bootstrap and `.tke` builds still use generated C plus the host C compiler.
