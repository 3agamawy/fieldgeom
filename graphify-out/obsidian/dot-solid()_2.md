---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:144)

```cpp
  std::shared_ptr<const api::Scene> solid() {
    std::shared_ptr<const api::Scene> s = scene();
    if (s->program == nullptr) throw Refused(409, "the model has no field: nothing to ask");
    return s;
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-scene()_2]] - `calls` [EXTRACTED]
- [[Model_2]] - `method` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122