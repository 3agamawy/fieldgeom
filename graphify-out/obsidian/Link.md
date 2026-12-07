---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# Link

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:59)

```cpp
// One short piece of an edge that is no line and no circle.
struct Link {
  ShortArc arc;  // arc.off infinite: nothing stands in for it, and points near its box are redone
  bool past_start = true;  // another link goes on there
  bool past_end = true;
  double fat = 0.0;  // the piece and what stands in for it are within this of the segment
  Vec3 middle;       // a point of the arc, and the way the edge runs there
  Vec3 way;
};
```
<!-- context:end -->

## Connections
- [[dot-link()_1]] - `references` [EXTRACTED]
- [[dot-out_of_reach()]] - `references` [EXTRACTED]
- [[Shared]] - `references` [EXTRACTED]
- [[ShortArc]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[arc_2]] - `defines` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[chain_of()]] - `references` [EXTRACTED]
- [[fat]] - `defines` [EXTRACTED]
- [[middle]] - `defines` [EXTRACTED]
- [[past_end]] - `defines` [EXTRACTED]
- [[past_start]] - `defines` [EXTRACTED]
- [[way]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104