---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:217)

```cpp
  // A conic or a B-spline curve, run upwards or downwards. A line is said by its ends.
  void curve(const Curve& c, bool up) {
    if (is_conic(c.kind)) {
      point(c.frame.origin);
      direction((up ? 1.0 : -1.0) * c.frame.z);
      length(c.params[0]);
      if (c.kind == CurveKind::Ellipse) {
        length(c.params[1]);
        two_way(c.frame.x, c.params[0] - c.params[1]);  // a circle has no long axis
      } else if (c.kind != CurveKind::Circle) {
        length(c.params[1]);
        direction(c.frame.x);
      }
    } else if (has_data(m_, c)) {
      const BSplineCurve& b = m_.splines[c.spline];
      const std::size_t n = b.points.size();
      put(b.degree);
      for (std::size_t i = 0; i < n; ++i) point(b.points[up ? i : n - 1 - i]);
      weights(b.weights, up);
      knots(b.knots, up);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-knots()]] - `calls` [EXTRACTED]
- [[dot-length()_1]] - `calls` [EXTRACTED]
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[dot-swept()_1]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[dot-weights()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Curve_13]] - `references` [EXTRACTED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41