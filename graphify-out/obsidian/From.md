---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 131"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# From

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula::From` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:18)

```cpp
  // Where a face comes from: a leaf of the program and the number of the face there.
  struct From {
    std::uint32_t leaf = 0;
    std::uint32_t face = 0;
  };
```
<!-- context:end -->

## Connections
- [[dot-rounded()]] - `references` [EXTRACTED]
- [[dot-source()]] - `references` [EXTRACTED]
- [[Formula]] - `defines` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[face_6]] - `defines` [EXTRACTED]
- [[leaf_3]] - `defines` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131