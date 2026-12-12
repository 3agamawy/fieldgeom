---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 267"
location: "L226"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Document::redo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::redo` · in [[document.cpp]] · [src/api/document.cpp:226](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:226)

```cpp
bool Document::redo() {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (!history_.redo()) return false;
  ++state_;
  return true;
}
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[History]] - `references` [INFERRED]
- [[document.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267