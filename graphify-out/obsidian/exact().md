---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:65)

```cpp
template <class R>
Exact<R> exact(IntervalOp op, R x, R y) {
  switch (op) {
    case IntervalOp::Add:
    case IntervalOp::Sub: {
      if (op == IntervalOp::Sub) y = -y;
      const R s = x + y;
      const R x1 = s - y;
      const R left = (x - x1) + (y - (s - x1));  // two-sum: x + y == s + left, exactly
      return around(s, left);
    }
    case IntervalOp::Mul: {
      if (x == R(0) || y == R(0)) return {R(0), R(0), true};
      const R p = x * y;
      const R left = std::fma(x, y, -p);  // x * y == p + left, exactly
      // A product so small that what it leaves is no float cannot be told this way.
      if (!usable(p) ||
          std::fabs(p) < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
        return {};
      }
      return around(p, left);
    }
    case IntervalOp::Div: {
      const R q = x / y;
      if (!usable(q) || !usable(x) ||
          std::fabs(x) < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
        return {};
      }
      const R r = std::fma(-q, y, x);  // x - q * y, exactly: the exact quotient is q + r / y
      return around(q, (r > R(0)) == (y > R(0)) ? std::fabs(r) : -std::fabs(r));
    }
    case IntervalOp::Sqrt: {
      const R s = std::sqrt(x);
      if (!usable(s) ||
          x < R(4) * std::numeric_limits<R>::min() / std::numeric_limits<R>::epsilon()) {
        return {};
      }
      return around(s, std::fma(-s, s, x));  // x - s * s, exactly
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[around()_1]] - `calls` [EXTRACTED]
- [[exact_high()]] - `calls` [EXTRACTED]
- [[exact_low()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[usable()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95