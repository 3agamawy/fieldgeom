---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 268"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_268
---

# Named

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:101)

```cpp
// What a sample's patch is, in the words of the file.
struct Named {
  api::PatchInfo info;
  const io::Part* part = nullptr;
  const brep::Face* face = nullptr;
  const char* surface = "";
  std::string occurrence;
  const graph::Node* node = nullptr;  // the primitive, where the surface is not an imported one
  const graph::Feature* feature = nullptr;  // the feature the surface belongs to, if any
  graph::Owner owner;                       // and under which face name
};
```
<!-- context:end -->

## Connections
- [[Face_16]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Node_9]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[Part_11]] - `references` [EXTRACTED]
- [[PatchInfo]] - `references` [EXTRACTED]
- [[face_17]] - `defines` [EXTRACTED]
- [[feature_1]] - `defines` [EXTRACTED]
- [[info_1]] - `defines` [EXTRACTED]
- [[name()]] - `references` [EXTRACTED]
- [[node_10]] - `defines` [EXTRACTED]
- [[occurrence_1]] - `defines` [EXTRACTED]
- [[owner_2]] - `defines` [EXTRACTED]
- [[part_10]] - `defines` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[surface_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_268