---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:36)

```cpp
Vec3 unit(const Vec3& v) {
  const double l = norm(v);
  return l > 0.0 && std::isfinite(l) ? v / l : v;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[corners()]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[free_ways()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[reach()]] - `calls` [EXTRACTED]
- [[thin_walls()]] - `calls` [EXTRACTED]
- [[wall_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211