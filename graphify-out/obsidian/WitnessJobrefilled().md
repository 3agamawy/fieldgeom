---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 384"
location: "L575"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# WitnessJob::refilled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::refilled` · in [[engine.cpp]] · [src/api/engine.cpp:575](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:575)

```cpp
const view::Refilled& WitnessJob::refilled() const {
  return static_cast<const Impl&>(*core_).refilled;
}
```
<!-- context:end -->

## Connections
- [[Refilled]] - `references` [EXTRACTED]
- [[WitnessJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384