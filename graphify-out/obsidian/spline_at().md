---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 108"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_108
---

# spline_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:46)

```cpp
// ------------------------------------------------------------------------- the references
// A point of a B-spline curve by the recurrence that defines its basis functions.
Vec3 spline_at(const BSplineCurve& c, double t) {
  const int p = static_cast<int>(c.degree);
  const int n = static_cast<int>(c.points.size());
  const auto knot = [&](int i) { return c.knots[static_cast<std::size_t>(i)]; };
  // The stretch between two knots that holds t. At the curve's last parameter: the last one.
  int k = p;
  for (int i = p; i < n; ++i) {
    if (knot(i) < knot(i + 1) && knot(i) <= t) {
      k = i;
    }
  }
  double basis[40] = {};  // basis[j]: the function that starts at knot k - p + j
  basis[p] = 1.0;
  for (int d = 1; d <= p; ++d) {
    for (int j = p - d; j <= p; ++j) {
      const int i = k - p + j;
      double v = 0.0;
      if (const double left = knot(i + d) - knot(i); left > 0.0) {
        v += (t - knot(i)) / left * basis[j];
      }
      if (j < p) {
        if (const double right = knot(i + d + 1) - knot(i + 1); right > 0.0) {
          v += (knot(i + d + 1) - t) / right * basis[j + 1];
        }
      }
      basis[j] = v;
    }
  }
  Vec3 sum{};
  double weight = 0.0;
  for (int j = 0; j <= p; ++j) {
    const auto i = static_cast<std::size_t>(k - p + j);
    const double w = basis[j] * (c.weights.empty() ? 1.0 : c.weights[i]);
    sum = sum + w * c.points[i];
    weight += w;
  }
  return sum / weight;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[spline_ref()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_108