---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::load` · in [[engine.h]] · [include/fieldgeom/api/engine.h:229](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:229)

```cpp
  // The same, and then the model's field: its solids prepared and its graph compiled.
  std::unique_ptr<LoadJob> load(std::unique_ptr<io::ByteSource> source,
                                const io::ImportOptions& options = {});
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[Engineload_file()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212