---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 102"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_102
---

# .apply()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::History::apply` · in [[history.h]] · [include/fieldgeom/graph/history.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h:79)

```cpp
  // One entry: several commands that belong together are one step of undo.
  bool apply(std::span<const Command> commands, std::string_view label, Diagnostics& found);
```
<!-- context:end -->

## Connections
- [[History]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_102