---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::edit` · in [[document.h]] · [include/fieldgeom/api/document.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:82)

```cpp
  // One edit of feature number `index` of solid number `solid`. False, with `why`: refused,
  // and nothing changed.
  bool edit(std::uint32_t solid, std::uint32_t index, const feature::RoundEdit& edit,
            std::string& why);
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190