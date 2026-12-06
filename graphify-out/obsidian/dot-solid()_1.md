---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L688"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:688](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:688)

```cpp
  void solid(const Solid& s) {
    u32(static_cast<std::uint32_t>(s.shells.size()));
    for (const Shell& shell : s.shells) {
      flag(shell.closed);
      u32(static_cast<std::uint32_t>(shell.faces.size()));
      for (const std::uint32_t fi : shell.faces) {
        u32(fi);  // the number an answer reports for this face
        if (!known(fi < m_.faces.size())) {
          continue;
        }
        const Face& f = m_.faces[fi];
        flag(f.same_sense);
        flag(f.complete);
        surface(f.surface);
        u32(static_cast<std::uint32_t>(f.loops.size()));
        for (const Loop& loop : f.loops) {
          u32(static_cast<std::uint32_t>(loop.coedges.size()));
          if (loop.coedges.empty()) {
            vertex(loop.vertex);
          }
          for (const CoEdge& ce : loop.coedges) {
            flag(ce.reversed);
            edge(ce.edge);
          }
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_1]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [EXTRACTED]
- [[Solid_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data