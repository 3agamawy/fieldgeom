---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 143"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# patch_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:84)

```cpp
// The record that a result carries for face number `face` of the leaf (fieldgeom/core/patch_id.h).
// THE one place where a record is formed. A face of an imported solid is an ImportedFace. A face
// of a shape designed here is a PrimitiveFace, also where the design was worked out into a solid
// first (`from`). compile() has refused whatever does not fit the record, so nothing is cut off
// here. A leaf that names no face (far from every face of an imported solid) gives kNoFace.
inline PatchId patch_of(const Leaf& leaf, std::uint32_t face) {
  const bool designed =
      leaf.kind != LeafKind::FaceSet || (leaf.from != nullptr && face < leaf.from->size());
  const FaceFrom from = named(leaf, face);
  return PatchId(designed ? SurfaceRole::PrimitiveFace : SurfaceRole::ImportedFace, from.source.v,
                 from.face >= PatchId::kNoFace ? PatchId::kNoFace : from.face, from.instance);
}
```
<!-- context:end -->

## Connections
- [[1. The provenance record]] - `references` [INFERRED]
- [[1. The provenance record built on 2026-12-10]] - `references` [INFERRED]
- [[Leaf]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[named()]] - `calls` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143