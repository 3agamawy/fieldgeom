---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:31)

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
- [[dot-find()_5]] - `method` [EXTRACTED]
- [[any_same_way()]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[first_face]] - `defines` [EXTRACTED]
- [[forward]] - `defines` [EXTRACTED]
- [[parent]] - `defines` [EXTRACTED]
- [[touched_edges]] - `defines` [EXTRACTED]
- [[touched_vertices]] - `defines` [EXTRACTED]
- [[turn_loops()]] - `references` [EXTRACTED]
- [[uint32_t_8]] - `references` [EXTRACTED]
- [[uint8_t_1]] - `references` [EXTRACTED]
- [[uses_1]] - `defines` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]
- [[vertex_seen]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117