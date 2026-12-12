---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 359"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_359
---

# .share()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::scan::FaceCover::share` · in [[compare.h]] · [include/fieldgeom/scan/compare.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h:56)

```cpp
  std::uint64_t points = 0;   // points of the part on this face
  std::uint64_t covered = 0;  // of those, the ones the scan reaches
  double share() const {
    return points == 0 ? 0.0 : static_cast<double>(covered) / static_cast<double>(points);
  }
```
<!-- context:end -->

## Connections
- [[FaceCover]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_359