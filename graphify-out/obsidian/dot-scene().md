---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 249"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::scene` · in [[engine.h]] · [include/fieldgeom/api/engine.h:134](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:134)

```cpp
  // After wait(): the scene. Null unless the job succeeded. A scene whose file holds nothing
  // that can be evaluated is still a scene: its diagnostics say why it has no program.
  std::shared_ptr<const Scene> scene() const;
```
<!-- context:end -->

## Connections
- [[LoadJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249