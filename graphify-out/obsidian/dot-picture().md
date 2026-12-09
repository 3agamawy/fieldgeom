---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 249"
location: "L164"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::picture` · in [[engine.h]] · [include/fieldgeom/api/engine.h:164](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:164)

```cpp
  // While it runs: the latest picture of a round (mesh::SurfaceOptions::on_round), to be shown
  // early. Null before the first and once the drawing is over. `number` counts the pictures so far.
  std::shared_ptr<const mesh::Surface> picture(std::uint64_t* number = nullptr) const;
```
<!-- context:end -->

## Connections
- [[SurfaceJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249