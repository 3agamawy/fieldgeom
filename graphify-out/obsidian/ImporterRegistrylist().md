---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# ImporterRegistry::list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry::list` · in [[engine.cpp]] · [src/api/engine.cpp:210](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:210)

```cpp
std::vector<io::ImporterInfo> ImporterRegistry::list() const {
  std::vector<io::ImporterInfo> out;
  for (const auto& i : importers_) out.push_back(i->info());
  return out;
}
```
<!-- context:end -->

## Connections
- [[ImporterInfo]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[vector_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity