---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L314"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# fit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:314](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:314)

```cpp
// Cubic pieces through the points of the walk. False when one is too far from a surface.
bool fit(const Carrier& a, const Carrier& b, const Walk& w, Curve& k) {
  k = Curve{};
  k.kind = CurveKind::BSpline;
  k.closed = w.closed;
  k.hi = static_cast<double>(w.points.size() - 1);
  k.a = kFar;
  k.bezier.push_back(w.points[0]);
  for (std::size_t i = 1; i < w.points.size(); ++i) {
    const Vec3 p = w.points[i - 1];
    const Vec3 q = w.points[i];
    const double turn = std::acos(std::clamp(dot(w.ways[i - 1], w.ways[i]), -1.0, 1.0));
    const double c = std::cos(0.25 * turn);
    const double arm = norm(q - p) / (3.0 * c * c);
    k.bezier.push_back(p + arm * w.ways[i - 1]);
    k.bezier.push_back(q - arm * w.ways[i]);
    k.bezier.push_back(q);
    k.a = std::min({k.a, roundness(a, q), roundness(b, q), norm(q - p) / std::max(turn, 1e-9)});
    for (const double u : {0.2, 0.5, 0.8}) {
      const Vec3 m = k.at(static_cast<double>(i - 1) + u);
      if (std::max(std::fabs(value(a, m)), std::fabs(value(b, m))) > 0.5 * kFit) return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-at()_1]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_10]] - `references` [EXTRACTED]
- [[Walk]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[followed()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[roundness()]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20