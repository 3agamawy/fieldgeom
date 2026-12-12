---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 384"
location: "L243"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# .cache()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::cache` · in [[engine.h]] · [include/fieldgeom/api/engine.h:243](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:243)

```cpp
  // After wait(): the cache. Null unless the job succeeded. One without points says why.
  std::shared_ptr<const view::WitnessCache> cache() const;
```
<!-- context:end -->

## Connections
- [[WitnessJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384