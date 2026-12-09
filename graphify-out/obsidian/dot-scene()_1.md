---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 215"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_215
---

# .scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:112](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:112)

```cpp
  std::shared_ptr<const api::Scene> scene() {
    if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
    const std::lock_guard<std::mutex> lock(mutex);
    load->wait();
    return load->scene();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-solid()_2]] - `calls` [EXTRACTED]
- [[Model_2]] - `method` [EXTRACTED]
- [[Scene_17]] - `references` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_215