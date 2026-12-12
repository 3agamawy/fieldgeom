---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 28"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:25)

```cpp
Vec3 unit(const Vec3& v) {
  const double l = norm(v);
  return l > 0.0 && std::isfinite(l) ? v / l : v;
}
```
<!-- context:end -->

## Connections
- [[dot-way()_1]] - `calls` [EXTRACTED]
- [[dot-way_back()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curvature()_2]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28