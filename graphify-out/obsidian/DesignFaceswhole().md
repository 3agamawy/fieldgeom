---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 290"
location: "L320"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# DesignFaces::whole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::whole` · in [[scene.cpp]] · [src/api/scene.cpp:320](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:320)

```cpp
bool DesignFaces::whole() const {
  const std::shared_ptr<const compile::Program>& made = get();
  if (made == nullptr) return false;
  const brep::FaceSetInfo& info = made->face_sets.at(0)->info();
  return info.exact == info.faces;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_2]] - `calls` [EXTRACTED]
- [[DesignFaces]] - `method` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290