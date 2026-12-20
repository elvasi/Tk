# Tk v0.9.30 — Composite Semantic Rules and Five-Version Checkpoint

- Added pure-Tk semantic rules for fixed-array element types/counts, integer
  index types, compile-time fixed-array bounds, slice index types, exact type
  assignment and array-literal length equality.
- Published the revised Tk 1.0 EBNF with canonical `[T; N]` fixed-array and
  `[]T` slice spellings, and `brk`/`cnt` control-flow spellings.
- Updated executable project status to v0.9.30 and exposed the new model states.
- Added interpreter and native `.tke` regression targets for all new models.
- This checkpoint remains a set of independently tested Tk models and frozen
  design contracts, not integrated array syntax, type-table allocation,
  parser/typechecker execution, aggregate runtime storage or native lowering.
