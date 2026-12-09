---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 232"
location: "L334"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# Scene::no_faces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene::no_faces` · in [[scene.cpp]] · [src/api/scene.cpp:334](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:334)

```cpp
void Scene::no_faces(Diagnostics& out) const {
  const std::string why = faces != nullptr ? faces->failed() : "";
  if (why.empty()) return;
  out.add(Severity::Info, "scene.no_faces", {}, 0,
          "the faces of the design were not worked out: " + why,
          "near edges a distance can be too small, and is then marked as a bound");
}
```
<!-- context:end -->

## Connections
- [[DesignFaces]] - `references` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Scene]] - `method` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232