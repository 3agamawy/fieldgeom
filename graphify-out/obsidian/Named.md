---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 138"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# Named

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:91)

```cpp
// What a sample's patch is, in the words of the file.
struct Named {
  api::PatchInfo info;
  const io::Part* part = nullptr;
  const brep::Face* face = nullptr;
  const char* surface = "";
  std::string occurrence;
  const graph::Node* node = nullptr;  // the primitive, where the surface is not an imported one
};
```
<!-- context:end -->

## Connections
- [[Face]] - `references` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[Part]] - `references` [EXTRACTED]
- [[PatchInfo]] - `references` [EXTRACTED]
- [[face_3]] - `defines` [EXTRACTED]
- [[info]] - `defines` [EXTRACTED]
- [[name()]] - `references` [EXTRACTED]
- [[node_5]] - `defines` [EXTRACTED]
- [[occurrence_1]] - `defines` [EXTRACTED]
- [[part_3]] - `defines` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_8]] - `references` [EXTRACTED]
- [[surface_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138