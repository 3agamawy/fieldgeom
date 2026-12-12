---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 267"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Document::undo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::undo` · in [[document.cpp]] · [src/api/document.cpp:219](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:219)

```cpp
bool Document::undo() {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (!history_.undo()) return false;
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