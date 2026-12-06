---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# cancel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:115)

```cpp
  std::atomic<bool> cancel{false};
```
<!-- context:end -->

## Connections
- [[JobCore]] - `defines` [EXTRACTED]
- [[JobJob()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity