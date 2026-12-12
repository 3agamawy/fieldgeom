---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L218"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# fallback_is_right()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:218](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:218)

```cpp
// Mark 71. The fallback: the range holds the exact result, and each end is the correctly rounded
// one or the float next to it on the outside.
template <class R>
void fallback_is_right(const char* type) {
  for (const IntervalOp op : kOps) {
    std::vector<B<R>> a;
    std::vector<B<R>> b;
    operands(op, kPairs, a, b);
    std::size_t checked = 0;
    std::size_t open = 0;     // the exact result is outside the range
    std::size_t loose = 0;    // an end is more than one float from the correctly rounded one
    std::size_t whole = 0;    // a divisor across zero: the whole line
    std::size_t nothing = 0;  // a root of numbers below zero: nothing
    for (std::size_t i = 0; i < kPairs; ++i) {
      const B<R> r = on_host(op, a[i], b[i]);
      if (op == IntervalOp::Div && zero_in(b[i])) {
        open += r.lo == -std::numeric_limits<R>::infinity() &&
                        r.hi == std::numeric_limits<R>::infinity()
                    ? 0
                    : 1;
        ++whole;
        continue;
      }
      if (op == IntervalOp::Sqrt && a[i].hi < R(0)) {
        open += std::isnan(r.lo) && std::isnan(r.hi) ? 0 : 1;
        ++nothing;
        continue;
      }
      const Exact<R> lo = exact_low(op, a[i], b[i]);
      const Exact<R> hi = exact_high(op, a[i], b[i]);
      if (!lo.known || !hi.known) continue;
      ++checked;
      open += r.lo <= lo.down && r.hi >= hi.up ? 0 : 1;
      loose += r.lo >= below(lo.down) && r.hi <= above(hi.up) ? 0 : 1;
    }
    EXPECT_EQ(open, 0U) << type << " " << name_of(op);
    EXPECT_EQ(loose, 0U) << type << " " << name_of(op);
    EXPECT_GT(checked, kPairs * 7 / 10) << type << " " << name_of(op);
    std::printf(
        "[ measured ] %s %-4s on the processor: %zu ranges checked against the exact result, %zu "
        "do not hold it, %zu have an end more than one float out (%zu the whole line, %zu "
        "nothing)\n",
        type, name_of(op), checked, open, loose, whole, nothing);
  }
}
```
<!-- context:end -->

## Connections
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[above()_1]] - `calls` [EXTRACTED]
- [[below()_1]] - `calls` [EXTRACTED]
- [[exact_high()]] - `calls` [EXTRACTED]
- [[exact_low()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[name_of()]] - `calls` [EXTRACTED]
- [[on_host()]] - `calls` [EXTRACTED]
- [[operands()]] - `calls` [EXTRACTED]
- [[zero_in()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95