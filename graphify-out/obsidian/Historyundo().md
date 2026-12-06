---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 121"
location: "L187"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# History::undo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::undo` · in [[history.cpp]] · [src/graph/history.cpp:187](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:187)

```cpp
bool History::undo() {
  if (at_ == 0) {
    return false;
  }
  --at_;
  return true;
}
```
<!-- context:end -->

## Connections
- [[History]] - `method` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121