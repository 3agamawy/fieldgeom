---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .attr_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::attr_name` · in [[schema.h]] · [src/step/schema.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:76)

```cpp
  std::string_view attr_name(Attr a) const { return info(a.owner).attrs[a.index]; }
```
<!-- context:end -->

## Connections
- [[dot-info()_4]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Readerfollow()]] - `calls` [INFERRED]
- [[Readerfollow_item()]] - `calls` [INFERRED]
- [[Readerfollow_optional()]] - `calls` [INFERRED]
- [[Readerunusable()]] - `calls` [INFERRED]
- [[Schema]] - `method` [EXTRACTED]
- [[string_view_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan