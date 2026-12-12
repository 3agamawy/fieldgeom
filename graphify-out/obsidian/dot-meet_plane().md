---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L545"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .meet_plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:545](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:545)

```cpp
  bool meet_plane(const Surface& a, const Surface& b) {
    const double up = dot(b.n, a.n);
    const double flat = norm(cross(a.n, b.n));
    const double h = dot(a.c - b.c, a.n);  // from b's centre to the plane
    switch (b.kind) {
      case Surface::kPlane: {
        if (flat < kParallel) return true;
        const Vec3 n = (1.0 / flat) * cross(a.n, b.n);
        const double da = dot(a.n, a.c);
        const double db = dot(b.n, b.c);
        const double s = flat * flat;
        line(((da - db * up) / s) * a.n + ((db - da * up) / s) * b.n, n, a, b);
        return true;
      }
      case Surface::kBall:
        if (std::fabs(h) < b.r - kTouch) {
          circle(b.c + h * a.n, a.n, std::sqrt(b.r * b.r - h * h), a, b);
        }
        return true;
      case Surface::kCylinder:
        if (flat < kParallel) {
          circle(b.c + (h * up) * b.n, b.n, b.r, a, b);
          return true;
        }
        if (std::fabs(up) < kParallel) {
          if (std::fabs(h) < b.r - kTouch) {
            const Vec3 side = std::sqrt(b.r * b.r - h * h) * cross(a.n, b.n);
            line(b.c + h * a.n + side, b.n, a, b);
            line(b.c + h * a.n - side, b.n, a, b);
          }
          return true;
        }
        return false;
      case Surface::kCone:
        if (flat < kParallel) {
          const double z = h * up;
          if (z > 0.0) circle(b.c + z * b.n, b.n, z * b.r, a, b);
          return true;
        }
        return false;
      case Surface::kRing:
        if (flat < kParallel) {
          if (std::fabs(h) < b.tube - kTouch) {
            const double w = std::sqrt(b.tube * b.tube - h * h);
            circle(b.c + h * a.n, b.n, b.r + w, a, b);
            circle(b.c + h * a.n, b.n, b.r - w, a, b);
          }
          return true;
        }
        if (std::fabs(up) < kParallel && std::fabs(h) < kTouch) {
          const Vec3 side = cross(a.n, b.n);
          circle(b.c + b.r * side, a.n, b.tube, a, b);
          circle(b.c - b.r * side, a.n, b.tube, a, b);
          return true;
        }
        return false;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-line()_1]] - `calls` [EXTRACTED]
- [[dot-meet()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28