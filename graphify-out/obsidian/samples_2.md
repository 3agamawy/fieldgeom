---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 148"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# samples

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.h]] · [apps/fg/view.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:42)

```cpp
  double at = 0.0;                    // where it cuts that axis, mm
  query::SliceRequest request;        // the plane and its points
  std::vector<eval::Sample> samples;  // one per point, row by row. Empty until evaluated
```
<!-- context:end -->

## Connections
- [[Slice]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148