---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 429"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_429
---

# cut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:92)

```cpp
  bool spans = true;       // take the entry of a ray from the equations where the design allows
  std::uint32_t most_steps = 2000;  // per ray. Beyond: Hit::Open
  std::optional<CutPlane> cut;      // none: the whole shape
```
<!-- context:end -->

## Connections
- [[DirectOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_429