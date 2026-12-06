---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L358"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# merge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:358](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:358)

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
- [[grow()_1]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers