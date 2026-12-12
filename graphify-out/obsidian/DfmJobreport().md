---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 167"
location: "L675"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# DfmJob::report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmJob::report` · in [[engine.cpp]] · [src/api/engine.cpp:675](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:675)

```cpp
const DfmReport& DfmJob::report() const { return static_cast<const Impl&>(*core_).result; }
```
<!-- context:end -->

## Connections
- [[DfmJob]] - `method` [EXTRACTED]
- [[DfmReport]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167