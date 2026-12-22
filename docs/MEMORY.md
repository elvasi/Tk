# Tk memory model

Current: arena allocation. Linux native programs bump-allocate from
a 256 MB arena; memory is reclaimed by the OS at exit.

`arena_reset()` rewinds the Linux arena bump pointer to its base so
later allocations reuse the same memory. It is a no-op on targets
without the arena (Windows/Mac allocation paths) and in the
interpreters. WARNING: reset invalidates every live arena allocation
(arrays, strings, structs). Only call it when no live reference into
the arena will be used again, e.g. between independent work batches.

Scope-exit reclamation and per-object free are future work.
