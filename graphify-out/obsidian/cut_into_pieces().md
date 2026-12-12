---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L546"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# cut_into_pieces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:546](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:546)

```cpp
void cut_into_pieces(const PatchFace& face, double sense, const Vec3& mid, double solid,
                     Pieces& out) {
  out.parts.clear();
  out.rest.clear();
  PatchExport(face, sense, mid, solid, out).run();
}
```
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `calls` [EXTRACTED]
- [[dot-freeform()]] - `calls` [INFERRED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Pieces_10]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch_pieces.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26