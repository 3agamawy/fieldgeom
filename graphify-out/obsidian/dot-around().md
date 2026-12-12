---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L628"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:628](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:628)

```cpp
  void around(Vec3 c, Vec3 n, const Surface& a, const Surface& b) {
    Trace s = trace(a, c, n);
    Trace t = trace(b, c, n);
    const auto put = [&](double r, double z) { circle(c + z * n, n, r, a, b); };
    if (s.round) std::swap(s, t);
    if (!s.round && !t.round) {
      const double det = s.dr * t.dz - s.dz * t.dr;
      if (std::fabs(det) < kParallel) return;
      const double at = ((t.r - s.r) * t.dz - (t.z - s.z) * t.dr) / det;
      put(s.r + at * s.dr, s.z + at * s.dz);
      return;
    }
    if (!s.round) {
      const double at = (t.r - s.r) * s.dr + (t.z - s.z) * s.dz;
      const double off = (t.r - s.r) * s.dz - (t.z - s.z) * s.dr;
      if (std::fabs(off) > t.radius - kTouch) return;
      const double w = std::sqrt(t.radius * t.radius - off * off);
      for (const double x : {at - w, at + w}) put(s.r + x * s.dr, s.z + x * s.dz);
      return;
    }
    const double dr = t.r - s.r;
    const double dz = t.z - s.z;
    const double far = hypot2(dr, dz);
    if (far < kTouch || far > s.radius + t.radius - kTouch ||
        far < std::fabs(s.radius - t.radius) + kTouch) {
      return;
    }
    const double x = (far * far + s.radius * s.radius - t.radius * t.radius) / (2.0 * far);
    const double y = std::sqrt(std::max(0.0, s.radius * s.radius - x * x));
    for (const double w : {y, -y}) {
      put(s.r + (x * dr - w * dz) / far, s.z + (x * dz + w * dr) / far);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-meet()]] - `calls` [EXTRACTED]
- [[dot-meet_turned()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28