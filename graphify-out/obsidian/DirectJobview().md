---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L516"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# DirectJob::view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob::view` · in [[engine.cpp]] · [src/api/engine.cpp:516](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:516)

```cpp
const view::DirectView& DirectJob::view() const { return static_cast<const Impl&>(*core_).view; }
```
<!-- context:end -->

## Connections
- [[DirectJob]] - `method` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88