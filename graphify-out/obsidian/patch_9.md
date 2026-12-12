---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 324"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:105](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:105)

```cpp
  std::vector<double> within;        // the surface is no farther from the point than this, mm
  std::vector<Vec3> normal;          // out of the material. Hit::Cut: the normal of the cut
  std::vector<std::uint32_t> patch;  // an index into `patches`, or kNoPatch
```
<!-- context:end -->

## Connections
- [[DirectView]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324