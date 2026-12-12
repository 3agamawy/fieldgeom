---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 295"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# spacing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[checks.h]] · [include/fieldgeom/api/checks.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:46)

```cpp
  scan::ReadOut read_out;   // certified deviations apart from lower bounds and unknowns
  scan::Coverage coverage;  // the other way round: how much of each face the scan shows
  double spacing = 0.0;     // the one that was used
```
<!-- context:end -->

## Connections
- [[ScanReport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295