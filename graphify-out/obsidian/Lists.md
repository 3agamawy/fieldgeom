---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L244"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Lists

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:244](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:244)

```cpp
struct Lists {
  Corners corners;
  std::vector<FaceRef> faces;
  std::vector<std::uint32_t> edges;
  std::vector<std::uint32_t> dark;
  double upper = kInf;  // the distance from the centre to the solid is at most this
  std::uint32_t side = brick::kOpen;
};
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `references` [EXTRACTED]
- [[dot-edge_entry()]] - `references` [EXTRACTED]
- [[dot-face()_2]] - `references` [EXTRACTED]
- [[dot-feet_of()]] - `references` [EXTRACTED]
- [[dot-narrow()]] - `references` [EXTRACTED]
- [[dot-visit()]] - `references` [EXTRACTED]
- [[dot-write()]] - `references` [EXTRACTED]
- [[Corners]] - `references` [EXTRACTED]
- [[FaceRef_1]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_2]] - `defines` [EXTRACTED]
- [[dark]] - `defines` [EXTRACTED]
- [[edges_6]] - `defines` [EXTRACTED]
- [[faces_11]] - `defines` [EXTRACTED]
- [[side_5]] - `defines` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[upper_1]] - `defines` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89