---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L435"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# ImporterRegistry::add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImporterRegistry::add` · in [[engine.cpp]] · [src/api/engine.cpp:435](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:435)

```cpp
// ---------------------------------------------------------------------------- importers
void ImporterRegistry::add(std::unique_ptr<io::Importer> importer) {
  if (importer) importers_.push_back(std::move(importer));
}
```
<!-- context:end -->

## Connections
- [[Importer]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249