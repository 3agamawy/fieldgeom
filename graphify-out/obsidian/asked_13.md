---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 409"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_409
---

# asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:70)

```cpp
  Vec3 inside_both;      // Cutting: a point that is certainly inside both
  bool reached = false;  // the interval is no wider than the tolerance asked
  std::uint64_t asked = 0;
```
<!-- context:end -->

## Connections
- [[Clearance]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_409