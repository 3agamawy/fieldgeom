---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# curved()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:74)

```cpp
brep::FaceSurface curved(brep::SurfaceKind kind, const Vec3& origin, double r, double big = 0.0,
                         double k = 0.0) {
  brep::FaceSurface s;
  s.found = true;
  s.g.kind = kind;
  s.g.frame.origin = origin;
  s.g.r = r;
  s.g.big = big;
  s.g.k = k;
  return s;
}
```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56