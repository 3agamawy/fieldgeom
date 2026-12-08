---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# ApiVersion

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ApiVersion` · in [[engine.h]] · [include/fieldgeom/api/engine.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:32)

```cpp
struct ApiVersion {
  std::uint16_t major = 0;  // a change here may break clients. 0: nothing is promised yet
  std::uint16_t minor = 5;
  std::uint16_t patch = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-version()]] - `references` [EXTRACTED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `implements` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[major_1]] - `defines` [EXTRACTED]
- [[minor_1]] - `defines` [EXTRACTED]
- [[patch_6]] - `defines` [EXTRACTED]
- [[uint16_t_2]] - `references` [EXTRACTED]
- [[uint16_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88