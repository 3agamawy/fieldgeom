---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 240"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# vertex_gap

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:91)

```cpp
  // Per Model::vertices: the largest gap between the vertex and the ends of the curves of its
  // edges, or the surface of a face it is alone on. Infinite when one of them could not be
  // measured.
  std::vector<double> vertex_gap;
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240