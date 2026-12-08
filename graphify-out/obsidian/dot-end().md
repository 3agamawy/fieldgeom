---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 180"
location: "L342"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# .end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::end` · in [[engine.cpp]] · [src/api/engine.cpp:342](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:342)

```cpp
  JobState end() {
    if (!cancelled()) return JobState::Succeeded;
    surface = {};
    return JobState::Cancelled;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180