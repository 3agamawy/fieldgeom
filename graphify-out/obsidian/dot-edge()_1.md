---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 113"
location: "L1273"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_113
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1273](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1273)

```cpp
  void edge(std::uint32_t index) {
    if (!known(index < m_.edges.size())) {
      return;
    }
    if (!first(edge_numbers_, next_edge_, index)) {
      return;
    }
    const Edge& e = m_.edges[index];
    vertex(e.v0);
    vertex(e.v1);
    f64(e.t0);
    f64(e.t1);
    flag(e.same_sense);
    if (!known(e.curve < m_.curves.size())) {
      return;
    }
    curve(m_.curves[e.curve]);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-first()_1]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_113