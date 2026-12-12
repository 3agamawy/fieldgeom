---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 324"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# normal

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:104)

```cpp
  std::vector<double> t;             // how far along its ray, mm. Meaningless for Hit::None
  std::vector<double> within;        // the surface is no farther from the point than this, mm
  std::vector<Vec3> normal;          // out of the material. Hit::Cut: the normal of the cut
```
<!-- context:end -->

## Connections
- [[DirectView]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324