---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L434"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .normal()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:434](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:434)

```cpp
  static Vec3 normal(const Surface& s, Vec3 p) {
    const double h = dot(p - s.c, s.n);
    const Vec3 flat = p - s.c - h * s.n;
    const double far = norm(flat);
    Vec3 n = s.n;
    switch (s.kind) {
      case Surface::kPlane:
        return n;
      case Surface::kBall:
        n = p - s.c;
        break;
      case Surface::kCylinder:
        n = flat;
        break;
      case Surface::kCone:
        n = (far > 0.0 ? 1.0 / far : 0.0) * flat - s.r * s.n;
        break;
      case Surface::kRing:
        n = p - s.c - (far > 0.0 ? s.r / far : 0.0) * flat;
        break;
    }
    const double one = norm(n);
    return one > 0.0 ? (1.0 / one) * n : s.n;
  }
```
<!-- context:end -->

## Connections
- [[dot-corner()_1]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28