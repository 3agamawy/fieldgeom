---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# id_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:108)

```cpp
std::string id_json(std::uint64_t id) { return "{\"id\":" + std::to_string(id) + "}"; }
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-open()_2]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122