---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L656"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# DfmJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:656](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:656)

```cpp
struct DfmJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  DfmRequest request;
  unsigned threads = 1;
  DfmReport result;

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
};
```
<!-- context:end -->

## Connections
- [[dot-run()_9]] - `method` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[DfmReport]] - `references` [EXTRACTED]
- [[DfmRequest_3]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[request_2]] - `defines` [EXTRACTED]
- [[result_7]] - `defines` [EXTRACTED]
- [[scene_41]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[threads_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88