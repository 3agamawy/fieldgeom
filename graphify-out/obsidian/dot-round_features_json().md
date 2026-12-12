---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .round_features_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::round_features_json` · in [[document.h]] · [include/fieldgeom/api/document.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:91)

```cpp
  // The round features as JSON, the same for every client:
  //   {"state": 3, "recognized": 8, "ambiguous": 0, "unsupported": 3, "features": [...]}
  // Each feature is what feature::write_json gives, with "solid", "index" and "now".
  std::string round_features_json() const;
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190