---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 322"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# Ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:81)

```cpp
// The two ends of an edge against the plane of a path.
struct Ends {
  int parity = 0;  // 1: the ends are on different sides, so the edge crosses an odd number of times
  IVec3 p0;
  IVec3 p1;
  Interval g0;  // the heights of the two ends above the plane
  Interval g1;
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[g0]] - `defines` [EXTRACTED]
- [[g1]] - `defines` [EXTRACTED]
- [[p0_1]] - `defines` [EXTRACTED]
- [[p1_1]] - `defines` [EXTRACTED]
- [[parity]] - `defines` [EXTRACTED]
- [[read_ends()]] - `references` [EXTRACTED]
- [[settle()]] - `references` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322