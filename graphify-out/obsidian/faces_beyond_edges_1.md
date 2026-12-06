---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Fixture Part Writers"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# faces_beyond_edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.h]] · [include/fieldgeom/brep/tessellate.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h:38)

```cpp
  // Faces that can reach beyond their edges and vertices: on spheres, tori and surfaces that
  // are not exact. When this is not zero the box may be too small.
  std::uint32_t faces_beyond_edges = 0;
```
<!-- context:end -->

## Connections
- [[Extent]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers