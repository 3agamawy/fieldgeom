---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L327"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# special_values()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:327](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:327)

```cpp
// Special values, the same in both types: zero, infinity, the largest and the smallest numbers.
template <class R>
void special_values() {
  using M = fg::IntervalMath<R>;
  // Read through volatile, so that the compiler works none of this out before the program runs.
  volatile R not_folded[3] = {std::numeric_limits<R>::infinity(), std::numeric_limits<R>::max(),
                              std::numeric_limits<R>::denorm_min()};
  const R inf = not_folded[0];
  const R big = not_folded[1];
  const R tiny = not_folded[2];
  // Zero times infinity is zero, as for sets of real numbers.
  B<R> r = M::mul({R(0), R(0)}, {R(1), inf});
  EXPECT_TRUE(r.lo <= R(0) && r.lo >= -tiny);
  EXPECT_TRUE(r.hi >= R(0) && r.hi <= tiny);
  // Infinite ends stay infinite, and a finite end next to them is still rounded outward.
  r = M::add({R(1), inf}, {R(1), R(2)});
  EXPECT_LE(r.lo, R(2));
  EXPECT_EQ(r.hi, inf);
  // An overflow: the exact sum is above the largest float, which is therefore a lower end.
  r = M::add({big, big}, {big, big});
  EXPECT_EQ(r.lo, big);
  EXPECT_EQ(r.hi, inf);
  // The smallest number halved is not zero: the range still holds it.
  r = M::mul({tiny, tiny}, {R(0.5), R(0.5)});
  EXPECT_LE(r.lo, R(0));
  EXPECT_GE(r.hi, tiny);
  // A divisor that holds zero gives the whole line, a root of numbers below zero nothing.
  r = M::div({R(1), R(2)}, {R(-1), R(1)});
  EXPECT_EQ(r.lo, -inf);
  EXPECT_EQ(r.hi, inf);
  r = M::div({R(1), R(2)}, {R(0), R(0)});
  EXPECT_EQ(r.lo, -inf);
  EXPECT_EQ(r.hi, inf);
  r = M::sqrt({R(-2), R(-1)});
  EXPECT_TRUE(std::isnan(r.lo) && std::isnan(r.hi));
  // The root of a range across zero is the root of its part from zero up.
  r = M::sqrt({R(-1), R(4)});
  EXPECT_EQ(r.lo, R(0));
  EXPECT_GE(r.hi, R(2));
  EXPECT_LE(r.hi, above(R(2)));
  r = M::sqrt({R(0), R(0)});
  EXPECT_EQ(r.lo, R(0));
  EXPECT_EQ(r.hi, R(0));
  // What holds nothing gives what holds nothing.
  r = M::add(M::invalid(), {R(1), R(2)});
  EXPECT_FALSE(M::is_valid(r));
  r = M::div(M::invalid(), {R(-1), R(1)});
  EXPECT_FALSE(M::is_valid(r));
}
```
<!-- context:end -->

## Connections
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[above()_1]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95