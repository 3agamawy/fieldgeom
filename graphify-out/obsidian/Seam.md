---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# Seam

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Seam` · in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:55)

```cpp
// An edge where the file's curves and surfaces miss each other, and by how much.
struct Seam {
  std::uint32_t edge = kNoIndex;  // index into Model::edges
  // The faces that use it, as indices into Model::faces. The second is kNoIndex when one does.
  std::uint32_t faces[2] = {kNoIndex, kNoIndex};
  double gap = 0.0;  // in mm: ModelCheck::edge_gap of the edge
};
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `references` [EXTRACTED]
- [[brepcheck.h]] - `contains` [EXTRACTED]
- [[edge_20]] - `defines` [EXTRACTED]
- [[faces_21]] - `defines` [EXTRACTED]
- [[gap]] - `defines` [EXTRACTED]
- [[uint32_t_104]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61