---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 45"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
---

# Named

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:105)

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
- [[Face_34]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Node_21]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[Part_19]] - `references` [EXTRACTED]
- [[PatchInfo]] - `references` [EXTRACTED]
- [[face_35]] - `defines` [EXTRACTED]
- [[feature_6]] - `defines` [EXTRACTED]
- [[info_1]] - `defines` [EXTRACTED]
- [[name()]] - `references` [EXTRACTED]
- [[node_22]] - `defines` [EXTRACTED]
- [[occurrence_1]] - `defines` [EXTRACTED]
- [[owner_1]] - `defines` [EXTRACTED]
- [[part_20]] - `defines` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]
- [[surface_23]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45