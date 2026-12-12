---
source_file: "src/mesh/elements.cpp"
type: "code"
community: "Community 28"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.cpp]] · [src/mesh/elements.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp:15)

```cpp
Vec3 unit(const Vec3& v, const Vec3& otherwise) {
  const double l = norm(v);
  return l > 0.0 && std::isfinite(l) ? v / l : otherwise;
}
```
<!-- context:end -->

## Connections
- [[dot-see()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[elements.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28