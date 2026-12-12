---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::open` · in [[document.cpp]] · [src/api/document.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:54)

```cpp
std::shared_ptr<Document> Document::open(std::shared_ptr<const Scene> scene) {
  return std::shared_ptr<Document>(new Document(std::move(scene)));
}
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[Scene_27]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378