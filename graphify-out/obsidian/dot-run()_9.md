---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L662"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:662](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:662)

```cpp
  JobState run() {
    if (scene == nullptr) {
      failure = "there is no scene to ask";
      return JobState::Failed;
    }
    result = api::dfm(*scene, request, threads, *this);
    if (!cancelled()) return JobState::Succeeded;
    result = {};
    return JobState::Cancelled;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[DfmJobImpl]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54