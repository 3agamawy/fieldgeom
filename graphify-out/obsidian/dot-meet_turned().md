---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L521"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .meet_turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:521](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:521)

```cpp
  // Neither is a plane, and `a` is no ball.
  bool meet_turned(const Surface& a, const Surface& b) {
    const bool ball = b.kind == Surface::kBall;
    const bool same = ball || norm(cross(a.n, b.n)) < kParallel;
    const Vec3 d = b.c - a.c;
    const Vec3 flat = d - dot(d, a.n) * a.n;
    const double apart = norm(flat);
    if (same && apart < kTouch) {
      around(a.c, a.n, a, b);
      return true;
    }
    if (same && !ball && a.kind == Surface::kCylinder && b.kind == Surface::kCylinder) {
      // Two lines, in the plane through both axes' common normal.
      const double x = (apart * apart + a.r * a.r - b.r * b.r) / (2.0 * apart);
      const double yy = a.r * a.r - x * x;
      if (apart > a.r + b.r - kTouch || apart < std::fabs(a.r - b.r) + kTouch) return true;
      const Vec3 u = (1.0 / apart) * flat;
      const Vec3 v = cross(a.n, u);
      const double y = std::sqrt(std::max(0.0, yy));
      line(a.c + x * u + y * v, a.n, a, b);
      line(a.c + x * u - y * v, a.n, a, b);
      return true;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-around()]] - `calls` [EXTRACTED]
- [[dot-line()_1]] - `calls` [EXTRACTED]
- [[dot-meet()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28