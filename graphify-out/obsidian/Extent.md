---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Community 55"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# Extent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Extent` · in [[tessellate.h]] · [include/fieldgeom/brep/tessellate.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h:41)

```cpp
struct Extent {
  bool valid = false;
  Vec3 min;
  Vec3 max;
  // Faces that can reach beyond their edges and vertices: on spheres, tori and surfaces that
  // are not exact. When this is not zero the box may be too small.
  std::uint32_t faces_beyond_edges = 0;
  std::uint32_t edges_not_measured = 0;  // their curve cannot be evaluated: vertices only
};
```
<!-- context:end -->

## Connections
- [[ModelExtent]] - `references` [EXTRACTED]
- [[TEST()_28]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box()_2]] - `references` [EXTRACTED]
- [[box_text()]] - `references` [EXTRACTED]
- [[edges_not_measured_1]] - `defines` [EXTRACTED]
- [[extent_of()]] - `references` [EXTRACTED]
- [[faces_beyond_edges_1]] - `defines` [EXTRACTED]
- [[grow()_1]] - `references` [EXTRACTED]
- [[max_2]] - `defines` [EXTRACTED]
- [[merge()_1]] - `references` [EXTRACTED]
- [[min_2]] - `defines` [EXTRACTED]
- [[tessellate.h]] - `contains` [EXTRACTED]
- [[uint32_t_58]] - `references` [EXTRACTED]
- [[valid_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_55