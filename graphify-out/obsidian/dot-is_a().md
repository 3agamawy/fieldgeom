---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .is_a()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::is_a` · in [[schema.h]] · [src/step/schema.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:66)

```cpp
  bool is_a(Ent e, Ent ancestor) const {
    const auto a = static_cast<std::size_t>(ancestor);
    return (info(e).ancestors[a / 64] >> (a % 64)) & 1u;
  }
```
<!-- context:end -->

## Connections
- [[dot-info()_4]] - `calls` [EXTRACTED]
- [[Ent]] - `references` [EXTRACTED]
- [[Readeris()]] - `calls` [INFERRED]
- [[Schema]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan