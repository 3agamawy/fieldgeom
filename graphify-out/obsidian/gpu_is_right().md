---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L264"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# gpu_is_right()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:264](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:264)

```cpp
// Mark 72. The GPU, with CUDA's directed rounding: the range holds the exact result, each end is
// the correctly rounded one, and the range lies inside the fallback's.
template <class R>
void gpu_is_right(const char* type) {
  for (const IntervalOp op : kOps) {
    std::vector<B<R>> a;
    std::vector<B<R>> b;
    operands(op, kPairs, a, b);
    std::vector<B<R>> out(kPairs);
    std::string why;
    if (!fg::gpu::interval_probe(op, a, b, out, why)) {
      GTEST_SKIP() << why;
    }
    std::size_t checked = 0;
    std::size_t open = 0;
    std::size_t not_tight = 0;  // an end is not the correctly rounded one
    std::size_t outside = 0;    // not inside the fallback's range
    for (std::size_t i = 0; i < kPairs; ++i) {
      const B<R> r = out[i];
      const B<R> host = on_host(op, a[i], b[i]);
      if ((op == IntervalOp::Div && zero_in(b[i])) || (op == IntervalOp::Sqrt && a[i].hi < R(0))) {
        const bool same = std::isnan(host.lo) ? std::isnan(r.lo) && std::isnan(r.hi)
                                              : r.lo == host.lo && r.hi == host.hi;
        if (!same && open == 0) {
          std::printf(
              "[ first ] %s: a [%g, %g] b [%g, %g] gives [%g, %g] on the GPU and [%g, %g] "
              "on the processor\n",
              name_of(op), double(a[i].lo), double(a[i].hi), double(b[i].lo), double(b[i].hi),
              double(r.lo), double(r.hi), double(host.lo), double(host.hi));
        }
        open += same ? 0 : 1;
        continue;
      }
      outside += r.lo >= host.lo && r.hi <= host.hi ? 0 : 1;
      const Exact<R> lo = exact_low(op, a[i], b[i]);
      const Exact<R> hi = exact_high(op, a[i], b[i]);
      if (!lo.known || !hi.known) continue;
      ++checked;
      open += r.lo <= lo.down && r.hi >= hi.up ? 0 : 1;
      not_tight += r.lo == lo.down && r.hi == hi.up ? 0 : 1;
    }
    EXPECT_EQ(open, 0U) << type << " " << name_of(op);
    EXPECT_EQ(not_tight, 0U) << type << " " << name_of(op);
    EXPECT_EQ(outside, 0U) << type << " " << name_of(op);
    EXPECT_GT(checked, kPairs * 7 / 10) << type << " " << name_of(op);
    std::printf(
        "[ measured ] %s %-4s on the GPU: %zu ranges checked against the exact result, %zu do "
        "not hold it, %zu have an end that is not the correctly rounded one, %zu reach outside "
        "the processor's range\n",
        type, name_of(op), checked, open, not_tight, outside);
  }
}
```
<!-- context:end -->

## Connections
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[exact_high()]] - `calls` [EXTRACTED]
- [[exact_low()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[name_of()]] - `calls` [EXTRACTED]
- [[on_host()]] - `calls` [EXTRACTED]
- [[operands()]] - `calls` [EXTRACTED]
- [[zero_in()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95