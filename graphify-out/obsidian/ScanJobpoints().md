---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L651"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# ScanJob::points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::points` · in [[engine.cpp]] · [src/api/engine.cpp:651](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:651)

```cpp
std::shared_ptr<const view::WitnessCache> ScanJob::points() const {
  return static_cast<const Impl&>(*core_).points;
}
```
<!-- context:end -->

## Connections
- [[ScanJob]] - `method` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88