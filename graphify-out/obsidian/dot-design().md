---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::design` · in [[document.h]] · [include/fieldgeom/api/document.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:72)

```cpp
  std::size_t size() const;                       // scenes in the row
  std::string label(std::size_t revision) const;  // what made it: "resize hole"
  bool design() const;                            // a shape file: it has parameters
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190