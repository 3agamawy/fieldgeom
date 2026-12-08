---
source_file: "include/fieldgeom/core/own_frame.h"
type: "code"
community: "Community 154"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# Pointer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Pointer` · in [[own_frame.h]] · [include/fieldgeom/core/own_frame.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/own_frame.h:25)

```cpp
// A vector that moves with the part.
struct Pointer {
  int tag = 0;  // what it comes from
  Vec3 v;
};
```
<!-- context:end -->

## Connections
- [[OwnVectors]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[own_frame.h]] - `contains` [EXTRACTED]
- [[tag]] - `defines` [EXTRACTED]
- [[v_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154