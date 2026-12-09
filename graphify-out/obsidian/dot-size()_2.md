---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 279"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# .size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::size` · in [[history.h]] · [include/fieldgeom/graph/history.h:85](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h:85)

```cpp
  std::size_t at() const { return at_; }                  // 0: the first shape
  std::size_t size() const { return revisions_.size(); }  // revisions, the first included
```
<!-- context:end -->

## Connections
- [[dot-size()_2]] - `calls` [EXTRACTED]
- [[History]] - `method` [EXTRACTED]
- [[size_t_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279