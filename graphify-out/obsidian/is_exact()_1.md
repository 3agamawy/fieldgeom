---
source_file: "src/brep/model.cpp"
type: "code"
community: "Web Stack Licences"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# is_exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.cpp]] · [src/brep/model.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/model.cpp:45)

```cpp
bool is_exact(const Model& m, const Face& f) noexcept {
  if (!f.complete || f.surface >= m.surfaces.size()) return false;
  if (!is_exact(m.surfaces[f.surface].kind)) return false;
  for (const Loop& loop : f.loops) {
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) return false;
      const Edge& e = m.edges[ce.edge];
      if (e.curve >= m.curves.size() || !is_exact(m.curves[e.curve].kind)) return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Face]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[brepmodel.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [INFERRED]
- [[is_exact()_1]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences