---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# leaves()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:103)

```cpp
// How far along the line p + t way it is to the outside of the box. 0 when p is outside it.
double leaves(const Box3& box, const Vec3& p, const Vec3& way) {
  double t = kInf;
  const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
  const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
  const double o[3] = {p.x, p.y, p.z};
  const double d[3] = {way.x, way.y, way.z};
  for (int a = 0; a < 3; ++a) {
    if (o[a] < lo[a] || o[a] > hi[a]) return 0.0;
    if (d[a] > 0.0) t = std::min(t, (hi[a] - o[a]) / d[a]);
    if (d[a] < 0.0) t = std::min(t, (lo[a] - o[a]) / d[a]);
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[reach()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211