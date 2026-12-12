---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L644"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# ScanJob::samples()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::samples` · in [[engine.cpp]] · [src/api/engine.cpp:644](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:644)

```cpp
std::span<const eval::Sample> ScanJob::samples() const {
  return static_cast<const Impl&>(*core_).samples;
}
```
<!-- context:end -->

## Connections
- [[Sample_23]] - `references` [EXTRACTED]
- [[ScanJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[span_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221