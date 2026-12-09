---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L384"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# SimulateJob::SimulateJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulateJob::SimulateJob` · in [[engine.cpp]] · [src/api/engine.cpp:384](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:384)

```cpp
SimulateJob::SimulateJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109