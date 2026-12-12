---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .doc()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:129](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:129)

```cpp
  std::shared_ptr<api::Document> doc() {
    if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
    const std::lock_guard<std::mutex> lock(mutex);
    if (document == nullptr) {
      load->wait();
      document = api::Document::open(load->scene());
    }
    return document;
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-scene()_2]] - `calls` [EXTRACTED]
- [[dot-state()_1]] - `calls` [EXTRACTED]
- [[Document]] - `references` [EXTRACTED]
- [[Model_2]] - `method` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122