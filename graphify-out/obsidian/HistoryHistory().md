---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 279"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# History::History()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::History` · in [[history.cpp]] · [src/graph/history.cpp:165](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:165)

```cpp
History::History(Shape first) {
  revisions_.push_back(std::move(first));
  labels_.emplace_back("start");
}
```
<!-- context:end -->

## Connections
- [[Shape_15]] - `references` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279