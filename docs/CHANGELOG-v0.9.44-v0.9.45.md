# Tk v0.9.44–v0.9.45

## v0.9.44 — Fixed-width inline byte storage

- Added `stdlib/bytecell.tk`, an executable seven-byte packed cell using one signed `i64`.
- Added checked byte read/write, append, insertion, removal, and prefix comparison.
- Added regression checks to the module's executable `main` and integrated interpreter/native runs into the Makefile.
- Storage updates are functional: each operation returns a new packed scalar; it does not mutate a heap allocation.

## v0.9.45 — Boundary and data-integrity hardening

- Added full-cell boundary coverage (all seven byte positions, including the high byte).
- Added invalid packed-value, invalid index, invalid byte, full-capacity append, insert/remove, and immutable-update checks.
- Documented the exact capacity and signed-integer range.

## Explicit limitations

This is a fixed-width inline storage primitive, not a dynamic byte buffer, heap allocator, source-file reader, token vector, or mutable array. The active compiler still lacks indexed array storage and a Tk-native file I/O interface. No changes were made to `src/tk.c`; the C bootstrap and temporary-C native backend remain unchanged.

## v0.9.46–v0.9.50 — Inline byte-cell operations

- Added bounded fill and reverse operations.
- Added byte search and lexicographic comparison.
- Added checked range copy into a zero-based packed result.
- Added byte-sum utility for compact checks and test fixtures.
- Expanded executable regression coverage for empty/full cells, invalid ranges, high-byte access, comparison ordering, copy boundaries, and source-value preservation.

The 7-byte limit remains intentional: it is a scalar-backed stepping stone until Tk supports actual indexed arrays and dynamic allocation. It should not be used as a substitute for a general byte buffer.


## v0.9.56 — Exact limb-based integer arithmetic helpers

- Added wrapping signed-i64 addition and subtraction by operating on two unsigned 32-bit limbs.
- Added signed overflow detection for addition and subtraction.
- Added unsigned 64-bit carry and borrow queries.
- Added regression cases for the 32-bit limb boundary, signed min/max wraparound, and unsigned carry/borrow.

These routines are pure-Tk library helpers. They do not change the bootstrap compiler's built-in arithmetic implementation or establish native arithmetic lowering.


## v0.9.57 — Full-width multiplication helpers

- Added unsigned 64x64-to-128 multiplication using four base-65536 limbs per operand.
- Exposed the low and high 64-bit product halves.
- Added signed-i64 wrapping multiplication and overflow detection using the full 128-bit product.
- Added cross-limb, all-ones, signed-boundary and overflow regression cases.

The implementation uses only Tk arithmetic and keeps intermediate values below 2^36. It does not alter built-in multiplication in the legacy bootstrap.


## v0.9.58 — Unsigned 64-bit division and remainder

- Added restoring division over all 64 numerator bits.
- Preserved the temporary 65th remainder bit across shifts, including divisors with the high bit set.
- Added quotient, remainder and explicit divisor-validity functions.
- Defined a sentinel for division by zero and added boundary/cross-limb regression cases.

The division helpers are pure Tk and do not modify built-in `/` or `%` semantics.


## v0.9.59 — Signed 64-bit division and remainder

- Added signed division with truncation toward zero.
- Added signed remainder with the numerator's sign.
- Added divisor validation and explicit MIN/-1 overflow detection.
- Added positive/negative operand combinations, zero-divisor and minimum-value tests.

The library defines MIN/-1 as wrapping to MIN; callers can detect that case with `tk_i64_div_overflow`. Built-in `/` and `%` are unchanged.


## v0.9.60 — Division fast paths and exhaustive small-domain checks

- Added unsigned division fast paths for numerator smaller than divisor, divisor one, and power-of-two divisors.
- Added a 32-by-7 exhaustive quotient/remainder cross-check against exact small-integer arithmetic.
- Retained the 64-step carry-aware restoring algorithm for general divisors.

The optimization is inside the pure-Tk helper library; it does not modify built-in `/` or `%`.
