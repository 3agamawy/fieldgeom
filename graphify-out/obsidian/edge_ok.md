---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 103"
location: "L343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# edge_ok

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:343](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:343)

```cpp
  std::vector<std::uint32_t> edge_of;  // Model::edges index -> d.edges index
  std::vector<char> edge_ok;           // by d.edges index: it has a stretch
```
<!-- context:end -->

## Connections
- [[Builder]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103