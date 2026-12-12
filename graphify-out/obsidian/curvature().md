---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# curvature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:47)

```cpp
// --------------------------------------------------------------------------------- curvature
query::Curvature curvature(const Scene& scene, const Vec3& p) {
  if (scene.program == nullptr) {
    query::Curvature none;
    none.why = "the model has no field";
    return none;
  }
  return query::curvature(*scene.program, p);
}
```
<!-- context:end -->

## Connections
- [[Scene_30]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[curvature()]] - `calls` [EXTRACTED]
- [[write_json()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390