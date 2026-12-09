---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 259"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .samples()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::samples` · in [[engine.h]] · [include/fieldgeom/api/engine.h:147](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:147)

```cpp
  // After wait(): one sample per point, in the order of the points. Empty unless the job
  // succeeded.
  std::span<const eval::Sample> samples() const;
```
<!-- context:end -->

## Connections
- [[EvalJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259