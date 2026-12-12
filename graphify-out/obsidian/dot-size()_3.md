---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 267"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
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
- [[dot-size()_3]] - `calls` [EXTRACTED]
- [[Documentlabel()]] - `calls` [INFERRED]
- [[Documentsize()]] - `calls` [INFERRED]
- [[History]] - `method` [EXTRACTED]
- [[size_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267