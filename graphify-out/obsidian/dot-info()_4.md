---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .info()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::info` · in [[schema.h]] · [src/step/schema.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:65)

```cpp
  const EntityInfo& info(Ent e) const { return entities_[static_cast<std::size_t>(e)]; }
```
<!-- context:end -->

## Connections
- [[dot-attr_name()]] - `calls` [EXTRACTED]
- [[dot-is_a()]] - `calls` [EXTRACTED]
- [[EntityInfo]] - `references` [EXTRACTED]
- [[Schema]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan