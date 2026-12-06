---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Fixture Part Writers"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# Extent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Extent` · in [[tessellate.h]] · [include/fieldgeom/brep/tessellate.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h:32)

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
- [[TEST()_14]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box()]] - `references` [EXTRACTED]
- [[box_text()]] - `references` [EXTRACTED]
- [[edges_not_measured_1]] - `defines` [EXTRACTED]
- [[extent_of()]] - `references` [EXTRACTED]
- [[faces_beyond_edges_1]] - `defines` [EXTRACTED]
- [[grow()_1]] - `references` [EXTRACTED]
- [[max_1]] - `defines` [EXTRACTED]
- [[merge()]] - `references` [EXTRACTED]
- [[min_1]] - `defines` [EXTRACTED]
- [[tessellate.h]] - `contains` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]
- [[valid_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers