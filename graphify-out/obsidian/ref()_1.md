---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:22)

```cpp
std::string ref(const SourceRef& s) { return "#" + std::to_string(s.entity_id); }
```
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `calls` [EXTRACTED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151