---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 359"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_359
---

# points

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.h]] · [include/fieldgeom/scan/compare.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h:65)

```cpp
  double reach = 0.0;            // mm: a point is covered when a triangle is no farther than this
  std::vector<FaceCover> faces;  // sorted by the record's bits
  std::uint64_t points = 0;
```
<!-- context:end -->

## Connections
- [[Coverage]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_359