---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# is_role()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:77)

```cpp
constexpr bool is_role(std::uint8_t value) {
  return role_name(static_cast<SurfaceRole>(value)) != nullptr;
}
```
<!-- context:end -->

## Connections
- [[patch_from_text()]] - `calls` [EXTRACTED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[role_name()]] - `calls` [EXTRACTED]
- [[uint8_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57