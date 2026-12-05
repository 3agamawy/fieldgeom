---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Vectors and Frames"
location: "L318"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Vectors_and_Frames
---

# merge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:318](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:318)

```cpp
void merge(Extent& into, const Extent& other) {
  if (other.valid) {
    grow(into, other.min);
    grow(into, other.max);
  }
  into.faces_beyond_edges += other.faces_beyond_edges;
  into.edges_not_measured += other.edges_not_measured;
}
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[grow()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Vectors_and_Frames