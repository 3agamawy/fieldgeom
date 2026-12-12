---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 40"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# .make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::make` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:88)

```cpp
  // Null, with `why` filled in, when the tool or a move cannot be used: see problem_of(), and
  // every move must have finite ends. At least one move.
  static std::shared_ptr<const Swept> make(Profile tool, std::vector<Move> moves,
                                           std::string* why = nullptr);
```
<!-- context:end -->

## Connections
- [[Swept]] - `method` [EXTRACTED]
- [[Sweptfirst()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40