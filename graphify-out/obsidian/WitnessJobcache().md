---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L572"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# WitnessJob::cache()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::cache` · in [[engine.cpp]] · [src/api/engine.cpp:572](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:572)

```cpp
std::shared_ptr<const view::WitnessCache> WitnessJob::cache() const {
  return static_cast<const Impl&>(*core_).cache;
}
```
<!-- context:end -->

## Connections
- [[WitnessCache]] - `references` [EXTRACTED]
- [[WitnessJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88