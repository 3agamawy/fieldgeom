---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Units Context"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Units_Context
---

# Context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Context` · in [[reader_impl.h]] · [src/step/reader_impl.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:68)

```cpp
  struct Context {
    io::Units units;
    double stated = -1.0;  // the stated uncertainty in millimetres. Negative: none
  };
```
<!-- context:end -->

## Connections
- [[Reader]] - `contains` [EXTRACTED]
- [[Units_4]] - `references` [EXTRACTED]
- [[stated]] - `defines` [EXTRACTED]
- [[units_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Units_Context