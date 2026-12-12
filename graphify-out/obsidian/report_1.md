---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L261"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# report

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:261](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:261)

```cpp
  io::TriangleMesh mesh;      // the scan as it is compared. The caller refines it if it wants to
  eval::EvalOptions options;  // within_mm above 0 lets the GPU answer
  ScanOptions report;
```
<!-- context:end -->

## Connections
- [[ScanRequest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295