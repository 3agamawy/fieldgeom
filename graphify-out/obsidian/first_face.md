---
source_file: "src/brep/check.cpp"
type: "code"
community: "Topology Scratch State"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Topology_Scratch_State
---

# first_face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:30)

```cpp
  std::vector<std::uint32_t> uses;        // per edge
  std::vector<std::uint32_t> forward;     // per edge: uses in the edge's own direction
  std::vector<std::uint32_t> first_face;  // per edge: local index of the first face using it
```
<!-- context:end -->

## Connections
- [[Scratch_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Topology_Scratch_State