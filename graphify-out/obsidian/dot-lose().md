---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L53"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_137
---

# .lose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::lose` · in [[simulator.h]] · [src/api/simulator.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:53)

```cpp
  bool lose() {
    lost_ = true;
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[Simulator]] - `method` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_137