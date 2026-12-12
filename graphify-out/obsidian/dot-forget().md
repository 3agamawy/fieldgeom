---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L363"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# .forget()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::forget` · in [[engine.h]] · [include/fieldgeom/api/engine.h:363](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:363)

```cpp
  // The scene will not be asked about again: its bricks leave the card, and their memory is free
  // for others once the jobs that still use them have ended.
  void forget(const std::shared_ptr<const Scene>& scene);
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212