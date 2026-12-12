---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .ask_every_move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::ask_every_move` · in [[stock.h]] · [include/fieldgeom/process/stock.h:99](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:99)

```cpp
  // true: every move is asked at every point, none is left out by its box. The answers are the
  // same bits either way. For the tests that show it.
  void ask_every_move(bool yes) { every_move_ = yes; }
```
<!-- context:end -->

## Connections
- [[Stock]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146