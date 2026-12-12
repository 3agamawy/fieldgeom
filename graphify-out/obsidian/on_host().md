---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# on_host()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:154)

```cpp
template <class R>
B<R> on_host(IntervalOp op, const B<R>& a, const B<R>& b) {
  using M = fg::IntervalMath<R>;
  switch (op) {
    case IntervalOp::Add:
      return M::add(a, b);
    case IntervalOp::Sub:
      return M::sub(a, b);
    case IntervalOp::Mul:
      return M::mul(a, b);
    case IntervalOp::Div:
      return M::div(a, b);
    case IntervalOp::Sqrt:
      return M::sqrt(a);
  }
  return M::invalid();
}
```
<!-- context:end -->

## Connections
- [[B_16]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95