---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# ellipse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:177](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:177)

```cpp
Profile ellipse(const Frame3& f, double a, double b) {
  Profile out;
  out.degree = 2;
  const Vec3 way[5] = {a * f.x, b * f.y, -a * f.x, -b * f.y, a * f.x};
  for (int k = 0; k < 4; ++k) {
    out.points.push_back(weighted(f.origin + way[k], 1.0));
    out.points.push_back(weighted(f.origin + way[k] + way[k + 1], kHalfRoot));
    out.points.push_back(weighted(f.origin + way[k + 1], 1.0));
    out.cuts.push_back(static_cast<double>(k));
  }
  out.cuts.push_back(4.0);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Profile_1]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]
- [[weighted()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190