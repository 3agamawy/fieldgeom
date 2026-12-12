---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# Cut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::Cut` · in [[stock.h]] · [include/fieldgeom/process/stock.h:105](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:105)

```cpp
  struct Cut {
    std::shared_ptr<const sweep::Swept> swept;
    FrameId frame;
    std::uint64_t first = 0;  // the number of its first move, from 1
  };
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Stock]] - `contains` [EXTRACTED]
- [[Swept_1]] - `references` [EXTRACTED]
- [[first_1]] - `defines` [EXTRACTED]
- [[frame]] - `defines` [EXTRACTED]
- [[shared_ptr_9]] - `references` [EXTRACTED]
- [[swept_2]] - `defines` [EXTRACTED]
- [[uint64_t_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146