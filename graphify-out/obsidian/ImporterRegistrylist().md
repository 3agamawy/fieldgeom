---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 212"
location: "L439"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# ImporterRegistry::list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry::list` · in [[engine.cpp]] · [src/api/engine.cpp:439](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:439)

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
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212