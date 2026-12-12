---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .state()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:140)

```cpp
  // 0 for a model that is not loaded yet.
  std::uint64_t state() {
    if (load->progress().state != api::JobState::Succeeded) return 0;
    return doc()->state();
  }
```
<!-- context:end -->

## Connections
- [[dot-doc()]] - `calls` [EXTRACTED]
- [[Model_2]] - `method` [EXTRACTED]
- [[uint64_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122