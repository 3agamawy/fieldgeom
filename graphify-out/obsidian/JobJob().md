---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Job::Job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:120)

```cpp
Job::Job(std::unique_ptr<Core> core) : core_(std::move(core)) {}
```
<!-- context:end -->

## Connections
- [[dot-wait()]] - `calls` [INFERRED]
- [[cancel]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity