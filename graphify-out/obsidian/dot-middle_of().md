---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .middle_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:189](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:189)

```cpp
  // A point that says where a curve is: on a line the one nearest to `near`, the middle of a
  // conic, the mean of the points of a B-spline curve.
  Vec3 middle_of(const Curve& c, Vec3 near) const {
    if (c.kind == CurveKind::Line) {
      const Vec3 x = c.frame.x / norm(c.frame.x);
      return c.frame.origin + dot(near - c.frame.origin, x) * x;
    }
    if (is_conic(c.kind) || !has_data(m_, c) || m_.splines[c.spline].points.empty()) {
      return c.frame.origin;
    }
    const std::vector<Vec3>& p = m_.splines[c.spline].points;
    Vec3 sum{};
    for (const Vec3& q : p) sum = sum + q;
    return sum / static_cast<double>(p.size());
  }
```
<!-- context:end -->

## Connections
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Curve_16]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41