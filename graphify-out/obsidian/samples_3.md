---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 266"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_266
---

# samples

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.h]] · [apps/fg/view.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:45)

```cpp
  double at = 0.0;                    // where it cuts that axis, mm
  query::SliceRequest request;        // the plane and its points
  std::vector<eval::Sample> samples;  // one per point, row by row. Empty until evaluated
```
<!-- context:end -->

## Connections
- [[Slice]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_266