---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 267"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# .label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::label` · in [[history.h]] · [include/fieldgeom/graph/history.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h:86)

```cpp
  std::size_t at() const { return at_; }                  // 0: the first shape
  std::size_t size() const { return revisions_.size(); }  // revisions, the first included
  std::string_view label(std::size_t revision) const { return labels_[revision]; }
```
<!-- context:end -->

## Connections
- [[Documentlabel()]] - `calls` [INFERRED]
- [[History]] - `method` [EXTRACTED]
- [[size_t_38]] - `references` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267