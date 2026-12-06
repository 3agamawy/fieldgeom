---
source_file: "src/brep/check.cpp"
type: "code"
community: "Topology Scratch State"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Topology_Scratch_State
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:27)

```cpp
// Working arrays shared by the shells of one model, reset after each shell through the lists of
// what was touched, so that a model with many small shells costs no more than its size.
struct Scratch {
  std::vector<std::uint32_t> uses;        // per edge
  std::vector<std::uint32_t> forward;     // per edge: uses in the edge's own direction
  std::vector<std::uint32_t> first_face;  // per edge: local index of the first face using it
  std::vector<std::uint8_t> vertex_seen;
  std::vector<std::uint32_t> touched_edges;
  std::vector<std::uint32_t> touched_vertices;
  std::vector<std::uint32_t> parent;  // union-find over the faces of the shell

  std::uint32_t find(std::uint32_t a) {
    while (parent[a] != a) {
      parent[a] = parent[parent[a]];
      a = parent[a];
    }
    return a;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-find()_4]] - `method` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[first_face]] - `defines` [EXTRACTED]
- [[forward]] - `defines` [EXTRACTED]
- [[parent_2]] - `defines` [EXTRACTED]
- [[touched_edges]] - `defines` [EXTRACTED]
- [[touched_vertices]] - `defines` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]
- [[uint8_t_5]] - `references` [EXTRACTED]
- [[uses_1]] - `defines` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]
- [[vertex_seen]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Topology_Scratch_State