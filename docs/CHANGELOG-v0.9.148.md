# Tk v0.9.148 — Generic functions (first stage)

- Syntax: `fn id<T>(x:T)->T { ret x }`
- Works in native codegen, Tk parser/checker, and interpreter
  (examples/generics.tk: id(42), id("hi"), first([7,8]))
- Stage 1 limits: type parameters are erased (single-word values),
  no monomorphisation, no generic structs, string-returning
  generic calls print as integers in native code.
- Bootstrap byte-identical, suites pass.
