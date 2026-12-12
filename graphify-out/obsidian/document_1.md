---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# document

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:121](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:121)

```cpp
  // The model with its edits (fieldgeom/api/document.h). Made when the loaded model is first
  // asked for. Every request asks the scene the document is on now.
  std::shared_ptr<api::Document> document;
```
<!-- context:end -->

## Connections
- [[Model_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122