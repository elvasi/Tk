# Tk v0.9.14 release notes

Tk v0.9.14 adds a Tk-written expression precedence model. Operators are assigned stable precedence levels, with higher numbers binding more tightly. The model describes assignment as right-associative, binary operators as left-associative, and prefix operators as right-nesting. It also distinguishes unary from binary use and excludes non-expression operators such as `->`.

The model and regression suite are included in interpreter and native `.tke` test targets. This does not yet change the legacy parser: the model is a verified Tk-language foundation that a future Tk parser can consume once module loading and dynamic token storage exist.

No C implementation was added or changed. The legacy C11 bootstrap and temporary C/GCC native backend remain. No performance gain is claimed.
