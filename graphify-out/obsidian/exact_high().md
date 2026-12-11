---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# exact_high()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:131)

```cpp
template <class R>
Exact<R> exact_high(IntervalOp op, const B<R>& a, const B<R>& b) {
  switch (op) {
    case IntervalOp::Add:
      return exact(op, a.hi, b.hi);
    case IntervalOp::Sub:
      return exact(op, a.hi, b.lo);
    case IntervalOp::Sqrt:
      return a.hi == R(0) ? Exact<R>{R(0), R(0), true} : exact(op, a.hi, R(0));
    default: {
      Exact<R> most{-std::numeric_limits<R>::infinity(), -std::numeric_limits<R>::infinity(), true};
      for (const R x : {a.lo, a.hi}) {
        for (const R y : {b.lo, b.hi}) {
          const Exact<R> e = exact(op, x, y);
          if (!e.known) return {};
          if (e.up > most.up || (e.up == most.up && e.down > most.down)) most = e;
        }
      }
      return most;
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