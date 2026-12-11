---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Community 218"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# bound_only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:50)

```cpp
  std::uint32_t covered = 0;     // on the part, but another face that lies in the same place wins
  std::uint32_t unknown = 0;     // the field gave no bound there
  std::uint32_t bound_only = 0;  // of shown and covered: answered with a bound only
```
<!-- context:end -->

## Connections
- [[FaceCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218