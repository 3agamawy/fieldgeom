---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 35"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# Design

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:238](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:238)

```cpp
// ----------------------------------------------------------------------------- one design
// Every kind once, in a design that has no symmetry. Way 0: each shape as it is first written.
// Way 1: each shape turned onto itself, by an angle of its own. Way 2: each shape written the
// other way round as well: end for end, a cone with its two diameters changed over, a box turned
// a quarter with two of its sizes changed over, a plane with a normal twice as long.
struct Design {
  Graph g;
  NodeId root;
};
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[design()_1]] - `references` [EXTRACTED]
- [[g_6]] - `defines` [EXTRACTED]
- [[root_10]] - `defines` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35