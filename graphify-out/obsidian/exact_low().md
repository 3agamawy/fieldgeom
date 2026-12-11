---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# exact_low()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:109](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:109)

```cpp
// The exact ends of an operation on two ranges, from the ends of the operands.
template <class R>
Exact<R> exact_low(IntervalOp op, const B<R>& a, const B<R>& b) {
  switch (op) {
    case IntervalOp::Add:
      return exact(op, a.lo, b.lo);
    case IntervalOp::Sub:
      return exact(op, a.lo, b.hi);
    case IntervalOp::Sqrt:
      return a.lo <= R(0) ? Exact<R>{R(0), R(0), true} : exact(op, a.lo, R(0));
    default: {
      Exact<R> least{std::numeric_limits<R>::infinity(), std::numeric_limits<R>::infinity(), true};
      for (const R x : {a.lo, a.hi}) {
        for (const R y : {b.lo, b.hi}) {
          const Exact<R> e = exact(op, x, y);
          if (!e.known) return {};
          if (e.down < least.down || (e.down == least.down && e.up < least.up)) least = e;
        }
      }
      return least;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[B_10]] - `references` [EXTRACTED]
- [[Exact]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[exact()]] - `calls` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95