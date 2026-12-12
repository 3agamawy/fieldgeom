---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L578"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# WitnessJob::dirty()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::dirty` · in [[engine.cpp]] · [src/api/engine.cpp:578](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:578)

```cpp
std::span<const Box3> WitnessJob::dirty() const { return static_cast<const Impl&>(*core_).dirty; }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[WitnessJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[span_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221