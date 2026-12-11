---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 219"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# spline_ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:183)

```cpp
Ref spline_ref(std::mt19937_64& rng, int degree, bool rational) {
  Ref r;
  const auto c = std::make_shared<BSplineCurve>(random_spline(rng, degree, rational));
  const std::size_t n = c->points.size();
  const double lo = c->knots[c->degree];
  const double hi = c->knots[n];
  double t0 = lo;
  double t1 = hi;
  if (rng() % 2 == 0) {
    t0 = lo + (hi - lo) * between(rng, 0.0, 0.45);
    t1 = hi - (hi - lo) * between(rng, 0.0, 0.45);
  }
  r.what = std::string(rational ? "rational" : "polynomial") + " B-spline of degree " +
           std::to_string(degree) + " with " + std::to_string(n) + " points";
  r.at = [c](double t) { return spline_at(*c, t); };
  for (std::size_t k = c->degree; k < n; ++k) {
    const double a = std::max(c->knots[k], t0);
    const double b = std::min(c->knots[k + 1], t1);
    if (a < b) {
      r.spans.emplace_back(a, b);
    }
  }
  const auto spans = r.spans;
  r.to_ref = [spans](std::size_t i, double t) {
    return spans[i].first + (spans[i].second - spans[i].first) * t;
  };
  const char* why = fg::brep::add_spline(*c, t0, t1, r.pieces);
  EXPECT_EQ(why, nullptr) << r.what << ": " << (why != nullptr ? why : "");
  sample(r, std::max(96, 24 * (degree + 1)));
  return r;
}
```
<!-- context:end -->

## Connections
- [[Ref]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_spline()]] - `calls` [EXTRACTED]
- [[sample()]] - `calls` [EXTRACTED]
- [[spline_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219