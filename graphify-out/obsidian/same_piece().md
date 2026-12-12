---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L587"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# same_piece()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:587](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:587)

```cpp
bool same_piece(const compile::Program& before, const compile::Leaf& a,
                const compile::Program& after, const compile::Leaf& b) {
  if (!same(a, b)) return false;
  if (a.kind != compile::LeafKind::FaceSet) return true;
  return a.resource < before.face_sets.size() && b.resource < after.face_sets.size() &&
         before.face_sets[a.resource] == after.face_sets[b.resource];
}
```
<!-- context:end -->

## Connections
- [[Leaf_14]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[dirty_boxes()]] - `calls` [EXTRACTED]
- [[same()_4]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333