---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 146"
location: "L1003"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .vertex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1003](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1003)

```cpp
  void vertex(std::uint32_t index) {
    if (!known(index < m_.vertices.size())) {
      return;
    }
    if (first(vertex_numbers_, next_vertex_, index)) {
      vec(m_.vertices[index].point);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_1]] - `calls` [EXTRACTED]
- [[dot-first()]] - `calls` [EXTRACTED]
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146