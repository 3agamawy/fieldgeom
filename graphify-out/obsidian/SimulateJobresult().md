---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 194"
location: "L430"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# SimulateJob::result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulateJob::result` · in [[engine.cpp]] · [src/api/engine.cpp:430](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:430)

```cpp
const SimulationResult& SimulateJob::result() const {
  return static_cast<const Impl&>(*core_).result;
}
```
<!-- context:end -->

## Connections
- [[SimulateJob]] - `method` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194