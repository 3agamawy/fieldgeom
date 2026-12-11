---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 45"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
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
- [[Face_27]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Node_15]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[Part_15]] - `references` [EXTRACTED]
- [[PatchInfo]] - `references` [EXTRACTED]
- [[face_28]] - `defines` [EXTRACTED]
- [[feature_1]] - `defines` [EXTRACTED]
- [[info_1]] - `defines` [EXTRACTED]
- [[name()]] - `references` [EXTRACTED]
- [[node_16]] - `defines` [EXTRACTED]
- [[occurrence_1]] - `defines` [EXTRACTED]
- [[owner_2]] - `defines` [EXTRACTED]
- [[part_14]] - `defines` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]
- [[surface_20]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45