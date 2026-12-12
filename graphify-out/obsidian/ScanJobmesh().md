---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 295"
location: "L648"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanJob::mesh()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::mesh` · in [[engine.cpp]] · [src/api/engine.cpp:648](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:648)

```cpp
const io::TriangleMesh& ScanJob::mesh() const {
  return static_cast<const Impl&>(*core_).request.mesh;
}
```
<!-- context:end -->

## Connections
- [[ScanJob]] - `method` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295