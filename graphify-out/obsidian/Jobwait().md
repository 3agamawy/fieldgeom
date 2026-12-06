---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 62"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_62
---

# Job::wait()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::wait` · in [[engine.cpp]] · [src/api/engine.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:133)

```cpp
JobState Job::wait() {
  if (core_->thread.joinable()) core_->thread.join();
  return progress().state;
}
```
<!-- context:end -->

## Connections
- [[Job]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[progress]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_62