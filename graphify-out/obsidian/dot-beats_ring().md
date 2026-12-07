---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 154"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# .beats_ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:162)

```cpp
  // For everything within r of a circle. Seen from outside the circle is the rim of a disc. Seen
  // from inside, with (a, b) the unit way from c to the circle in the half plane of the axis, its
  // distance is at least a (R - rho) + b h, which is concave because rho is convex and a > 0.
  bool beats_ring(const Vec3& c, const Frame3& f, double R, double r) const {
    const Vec3 l = to_local(f, c);
    const double rho = std::hypot(l.x, l.y);
    if (rho >= R) {
      return beats(c, f.origin + rotate(f, Vec3{l.x * R / rho, l.y * R / rho, 0.0}), r);
    }
    const double len = std::hypot(R - rho, l.z);
    if (!(len > r + pad)) {
      return false;
    }
    double lower[8];
    for (int k = 0; k < 8; ++k) {
      const Vec3 p = to_local(f, at[k]);
      lower[k] = ((R - rho) * (R - std::hypot(p.x, p.y)) + l.z * p.z) / len - r;
    }
    return beats(lower);
  }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[rotate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_154