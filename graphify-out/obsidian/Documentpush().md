---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::push()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::push` · in [[document.cpp]] · [src/api/document.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:95)

```cpp
// Called with the history already one step on: what was undone before is dropped, as the
// history dropped it.
void Document::push(std::shared_ptr<const Scene> scene, feature::EditBook book) {
  scenes_.resize(history_.at());
  books_.resize(history_.at());
  scenes_.push_back(std::move(scene));
  books_.push_back(std::move(book));
  ++state_;
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[Document]] - `method` [EXTRACTED]
- [[EditBook]] - `references` [EXTRACTED]
- [[Scene_27]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378