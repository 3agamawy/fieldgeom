---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 28"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# distance_to_triangle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:46)

```cpp
// The nearest point of a triangle, by the regions of its plane (Ericson, Real-Time Collision
// Detection, 5.1.5: a corner, a side or the inside).
double distance_to_triangle(const Vec3& p, const Vec3& a, const Vec3& b, const Vec3& c) {
  const Vec3 ab = b - a;
  const Vec3 ac = c - a;
  const Vec3 ap = p - a;
  const double d1 = dot(ab, ap);
  const double d2 = dot(ac, ap);
  if (d1 <= 0.0 && d2 <= 0.0) return norm(ap);
  const Vec3 bp = p - b;
  const double d3 = dot(ab, bp);
  const double d4 = dot(ac, bp);
  if (d3 >= 0.0 && d4 <= d3) return norm(bp);
  const double vc = d1 * d4 - d3 * d2;
  if (vc <= 0.0 && d1 >= 0.0 && d3 <= 0.0) {
    const double v = d1 / (d1 - d3);
    return norm(ap - v * ab);
  }
  const Vec3 cp = p - c;
  const double d5 = dot(ab, cp);
  const double d6 = dot(ac, cp);
  if (d6 >= 0.0 && d5 <= d6) return norm(cp);
  const double vb = d5 * d2 - d1 * d6;
  if (vb <= 0.0 && d2 >= 0.0 && d6 <= 0.0) {
    const double w = d2 / (d2 - d6);
    return norm(ap - w * ac);
  }
  const double va = d3 * d6 - d5 * d4;
  if (va <= 0.0 && (d4 - d3) >= 0.0 && (d5 - d6) >= 0.0) {
    const double w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
    return norm(bp - w * (c - b));
  }
  const double sum = va + vb + vc;
  if (!(sum > 0.0)) {
    // A triangle with no area: the nearest of its sides.
    const auto side = [&](const Vec3& s, const Vec3& e) {
      const Vec3 d = e - s;
      const double l2 = dot(d, d);
      const double t = l2 > 0.0 ? std::clamp(dot(p - s, d) / l2, 0.0, 1.0) : 0.0;
      return norm(p - s - t * d);
    };
    return std::min({side(a, b), side(b, c), side(c, a)});
  }
  const double v = vb / sum;
  const double w = vc / sum;
  return norm(ap - v * ab - w * ac);
}
```
<!-- context:end -->

## Connections
- [[dot-reaches()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[compare.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28