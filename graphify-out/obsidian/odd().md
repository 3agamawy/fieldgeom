---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# odd()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:199](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:199)

```cpp
// Does the path cross the face's boundary an odd number of times?
Tri odd(const FaceSet::Data& d, const PFace& f, const Path& path) {
  int count = 0;
  for (const TrimUse& use : f.trim) {
    if (!cross_edge(d, d.edges[use.edge], path, count)) {
      return Tri::Maybe;
    }
  }
  return (count & 1) != 0 ? Tri::Yes : Tri::No;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[in_plane()]] - `calls` [EXTRACTED]
- [[in_ruled()]] - `calls` [EXTRACTED]
- [[in_sphere()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders