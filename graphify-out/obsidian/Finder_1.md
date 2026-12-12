---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Finder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:229](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:229)

```cpp
struct Finder {
  std::size_t which = 0;  // of the witnesses that are looked at
  Vec3 way;               // from the point, in the plane of its disc, of unit length
  double lo = 0.0;        // this far the way is on the piece
  double hi = 0.0;        // here it is beyond an end
  eval::Sample got;       // the field's answer at hi
};
```
<!-- context:end -->

## Connections
- [[Sample_26]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[end_of()]] - `references` [EXTRACTED]
- [[got]] - `defines` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[lo_10]] - `defines` [EXTRACTED]
- [[size_t_35]] - `references` [EXTRACTED]
- [[way_3]] - `defines` [EXTRACTED]
- [[which]] - `defines` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246