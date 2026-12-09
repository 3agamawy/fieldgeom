---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 318"
location: "L440"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# round_edges()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:440](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:440)

```cpp
// On a sphere and on a torus an edge is a circle or a curve in pieces.
bool round_edges(const FaceSet::Data& d, const PFace& f) {
  for (const TrimUse& use : f.trim) {
    const PEdge& e = d.edges[use.edge];
    if (e.pieces == kNoIndex && e.st.kind != CurveKind::Circle) {
      return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Data_2]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[prepare_sphere()]] - `calls` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318