---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 219"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# random_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:134)

```cpp
BSplineCurve random_spline(std::mt19937_64& rng, int degree, bool rational) {
  BSplineCurve c;
  c.degree = static_cast<std::uint32_t>(degree);
  const int n = degree + 1 + static_cast<int>(rng() % 6);
  // The control points are a walk, so that the curve looks like an edge and not like a tangle.
  Vec3 at = random_point(rng, 20.0);
  const double step = between(rng, 1.0, 9.0);
  for (int i = 0; i < n; ++i) {
    c.points.push_back(at);
    at = at + random_point(rng, step);
    if (rational) {
      c.weights.push_back(between(rng, 0.3, 3.0));
    }
  }
  // Knots that never decrease. Most curves reach their end points (their first and last knots
  // count degree + 1 times). Inside, a knot counts at most `degree` times: the curve stays in
  // one piece.
  const bool clamped = rng() % 4 != 0;
  const int count = n + degree + 1;
  double t = between(rng, -3.0, 3.0);
  int run = 1;
  for (int i = 0; i < count; ++i) {
    bool repeat = false;
    if (i > 0) {
      const bool at_end = i <= degree || i >= n + 1;
      repeat = at_end ? clamped : (run < degree && rng() % 4 == 0);
      if (i == degree + 1 || i == n) {
        repeat = repeat && i != degree + 1;  // the range of parameters is never empty
      }
      if (run >= degree + 1) {
        repeat = false;
      }
    }
    if (i == n && clamped) {
      repeat = false;  // the last knot is a new one, counted degree + 1 times
    }
    if (repeat) {
      ++run;
    } else {
      if (i > 0) {
        t += between(rng, 0.2, 2.0);
      }
      run = 1;
    }
    c.knots.push_back(t);
  }
  return c;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[spline_ref()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219