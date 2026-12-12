---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# operands()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:174)

```cpp
// Seeded operands: numbers of both signs over many sizes, ranges of one number and wider ones,
// some across zero.
template <class R>
void operands(IntervalOp op, std::size_t count, std::vector<B<R>>& a, std::vector<B<R>>& b) {
  std::mt19937_64 rng(0x5eed'0003ULL + static_cast<std::uint64_t>(op) * 16 + sizeof(R));
  const int reach = sizeof(R) == 4 ? 20 : 40;
  const auto number = [&] {
    const double mantissa = 1.0 + static_cast<double>(rng() >> 11) * 0x1.0p-53;
    const int exponent = static_cast<int>(rng() % static_cast<unsigned>(2 * reach + 1)) - reach;
    const R v = static_cast<R>(std::ldexp(mantissa, exponent));
    return (rng() & 1U) != 0 ? -v : v;
  };
  const auto range = [&] {
    const R x = number();
    if ((rng() & 3U) == 0) return B<R>{x, x};
    const R y = (rng() & 1U) != 0 ? number() : x * (R(1) + std::numeric_limits<R>::epsilon() * 8);
    return x < y ? B<R>{x, y} : B<R>{y, x};
  };
  a.resize(count);
  b.resize(count);
  for (std::size_t i = 0; i < count; ++i) {
    a[i] = range();
    b[i] = range();
    if (op == IntervalOp::Sqrt && (rng() & 7U) != 0) {
      a[i] = {std::fabs(a[i].lo) < std::fabs(a[i].hi) ? std::fabs(a[i].lo) : std::fabs(a[i].hi),
              std::fabs(a[i].lo) < std::fabs(a[i].hi) ? std::fabs(a[i].hi) : std::fabs(a[i].lo)};
    }
  }
}
```
<!-- context:end -->

## Connections
- [[B_16]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_67]] - `references` [EXTRACTED]
- [[vector_151]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95