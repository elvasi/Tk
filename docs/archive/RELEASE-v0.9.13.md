# Tk v0.9.13 release notes

Tk v0.9.13 adds a Tk-written operator model for the compiler front end. It assigns stable IDs to the 16 currently supported operators and makes multi-character matching explicit. The seven valid two-byte operators use longest-match recognition. Invalid pairs such as `+-` do not become a single token; the caller can emit `+` and reprocess `-`. The model also identifies `//` and `/*` as comment openers so they are not emitted as division operators.

The component and its regression program pass interpreter and native `.tke` tests in the development environment. The model remains a standalone Tk module because module loading is not implemented. It is not yet wired into the active bootstrap lexer.

No C implementation was added or changed. The legacy C11 bootstrap and temporary C/GCC backend remain. This release claims no runtime speed improvement.
