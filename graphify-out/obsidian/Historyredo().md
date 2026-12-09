---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 279"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# History::redo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::redo` · in [[history.cpp]] · [src/graph/history.cpp:195](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:195)

```cpp
bool History::redo() {
  if (at_ + 1 >= revisions_.size()) {
    return false;
  }
  ++at_;
  return true;
}
```
<!-- context:end -->

## Connections
- [[History]] - `method` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279