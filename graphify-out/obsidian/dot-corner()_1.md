---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L480"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .corner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:480](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:480)

```cpp
  // Two faces make four corners around their edge. The way into the one that is different.
  Vec3 corner(Vec3 m, const Surface& a, const Surface& b) const {
    const Vec3 na = normal(a, m);
    const Vec3 nb = normal(b, m);
    const double c = dot(na, nb);
    const double h = 2e-5 * std::max(1.0, size_);
    Vec3 way[4];
    int metal[4] = {0, 0, 0, 0};
    int sum = 0;
    for (int i = 0; i < 4; ++i) {
      const double sa = (i & 1) != 0 ? 1.0 : -1.0;
      const double sb = (i & 2) != 0 ? 1.0 : -1.0;
      way[i] = sa * na + sb * nb;
      // Between the two faces, not between their normals.
      const double len = std::sqrt(std::max(1e-12, 2.0 + 2.0 * sa * sb * c));
      way[i] = (1.0 / len) * way[i];
      const Vec3 w = m + h * way[i];
      const f::Slot s = f::run(view_, f::point(view_, w.x, w.y, w.z));
      metal[i] = s.hi < 0.0F ? 1 : (s.lo > 0.0F ? -1 : 0);
      sum += metal[i];
    }
    for (int i = 0; i < 4; ++i) {
      if ((sum == -2 && metal[i] == 1) || (sum == 2 && metal[i] == -1)) return way[i];
    }
    return {0.0, 0.0, 0.0};
  }
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-line()_1]] - `calls` [EXTRACTED]
- [[dot-normal()]] - `calls` [EXTRACTED]
- [[dot-point()]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28