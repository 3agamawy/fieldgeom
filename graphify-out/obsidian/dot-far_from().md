---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L459"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .far_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:459](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:459)

```cpp
  // How far p is from the whole surface.
  static double far_from(const Surface& s, Vec3 p) {
    const double h = dot(p - s.c, s.n);
    const double far = norm(p - s.c - h * s.n);
    switch (s.kind) {
      case Surface::kPlane:
        return std::fabs(h);
      case Surface::kBall:
        return std::fabs(norm(p - s.c) - s.r);
      case Surface::kCylinder:
        return std::fabs(far - s.r);
      case Surface::kCone: {
        const double len = std::hypot(s.r, 1.0);
        const double along = (far * s.r + h) / len;
        return along > 0.0 ? std::fabs(far - h * s.r) / len : norm(p - s.c);
      }
      case Surface::kRing:
        return std::fabs(std::hypot(far - s.r, h) - s.tube);
    }
    return 0.0;
  }
```
<!-- context:end -->

## Connections
- [[dot-find_pairs()]] - `calls` [EXTRACTED]
- [[dot-meet_somehow()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28