---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::open` · in [[document.h]] · [include/fieldgeom/api/document.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:59)

```cpp
  // Never null. A scene without a field gives a document that refuses every edit.
  static std::shared_ptr<Document> open(std::shared_ptr<const Scene> scene);
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190