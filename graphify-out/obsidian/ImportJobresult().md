---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 212"
location: "L275"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# ImportJob::result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::result` · in [[engine.cpp]] · [src/api/engine.cpp:275](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:275)

```cpp
const io::ImportResult& ImportJob::result() const {
  return static_cast<const Impl&>(*core_).result;
}
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212