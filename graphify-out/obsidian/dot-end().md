---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L368"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::end` · in [[engine.cpp]] · [src/api/engine.cpp:368](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:368)

```cpp
  JobState end() {
    if (!cancelled()) return JobState::Succeeded;
    surface = {};
    return JobState::Cancelled;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[dot-run()_11]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249