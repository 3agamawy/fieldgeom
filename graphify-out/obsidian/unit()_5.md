---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 9"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:171)

```cpp
Vec3 unit(const Vec3& v, const Vec3& otherwise) {
  const double l = norm(v);
  return l > 0.0 && std::isfinite(l) ? v / l : otherwise;
}
```
<!-- context:end -->

## Connections
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_4]] - `calls` [INFERRED]
- [[surface.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9