---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# ImportJob::ImportJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::ImportJob` · in [[engine.cpp]] · [src/api/engine.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:147)

```cpp
ImportJob::ImportJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity