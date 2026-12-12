---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L392"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::end` · in [[engine.cpp]] · [src/api/engine.cpp:392](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:392)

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
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54