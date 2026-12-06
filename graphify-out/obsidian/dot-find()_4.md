---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::find` · in [[schema.h]] · [src/step/schema.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:64)

```cpp
  // Ent::None when the name is not an entity of the table.
  Ent find(std::string_view name) const;
```

Defined at [src/step/schema.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:131):

```cpp
Ent Schema::find(std::string_view name) const {
  const auto it = by_name_.find(name);
  return it == by_name_.end() ? Ent::None : it->second;
}
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `calls` [INFERRED]
- [[Ent]] - `references` [EXTRACTED]
- [[Schema]] - `method` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan