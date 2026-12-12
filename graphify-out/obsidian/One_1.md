---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 444"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_444
---

# One

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::One` · in [[frames.h]] · [include/fieldgeom/process/frames.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:72)

```cpp
  struct One {
    std::string name;
    FrameId parent;
    Frame3 placed;
    IAffine down;  // parent -> this frame
    IAffine up;    // this frame -> parent
  };
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `contains` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[down_1]] - `defines` [EXTRACTED]
- [[name_39]] - `defines` [EXTRACTED]
- [[parent_3]] - `defines` [EXTRACTED]
- [[placed_9]] - `defines` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[up_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_444