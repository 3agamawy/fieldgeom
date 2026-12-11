---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 284"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# Context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Context` · in [[reader_impl.h]] · [src/step/reader_impl.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:72)

```cpp
  struct Context {
    io::Units units;
    double stated = -1.0;  // the stated uncertainty in millimetres. Negative: none
  };
```
<!-- context:end -->

## Connections
- [[Reader]] - `contains` [EXTRACTED]
- [[Units_5]] - `references` [EXTRACTED]
- [[stated_2]] - `defines` [EXTRACTED]
- [[units_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284