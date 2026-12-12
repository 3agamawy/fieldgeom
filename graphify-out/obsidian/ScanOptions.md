---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 295"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanOptions` · in [[checks.h]] · [include/fieldgeom/api/checks.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:39)

```cpp
// ------------------------------------------------------------------------------ #9: a scan
struct ScanOptions {
  double spacing = 0.0;  // of the points of the part the coverage is counted on. 0: chosen
  double reach = 0.0;    // a point is shown when a triangle is no farther than this. 0: spacing
};
```
<!-- context:end -->

## Connections
- [[ScanRequest]] - `references` [EXTRACTED]
- [[checks.h]] - `contains` [EXTRACTED]
- [[reach_6]] - `defines` [EXTRACTED]
- [[scan_report()]] - `references` [EXTRACTED]
- [[spacing_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295