---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# value

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:66)

```cpp
  // The field at the point. When lower_ok, the true signed distance to the swept solid is at
  // least value.lo(); when upper_ok, at most value.hi().
  Interval value;
```
<!-- context:end -->

## Connections
- [[SweptSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14