# Tk v0.9.128 — user functions in native codegen

compiler/native_codegen.tk now emits every function definition with
its own frame, parameters copied from the stack, calls with argument
cleanup, forward declarations skipped, and recursion.

Proof sample compiled Tk -> ELF with no external tools prints:
45 (loop sum), 55 (recursive fib(10)), 42 (sub2(50,8), argument
order), 1. Same in interpreter and native paths.

Next: strings and arrays in native codegen, then bootstrap test.
