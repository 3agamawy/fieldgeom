---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 466"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_466
---

# Placed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Placed` · in [[frames.h]] · [include/fieldgeom/process/frames.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:40)

```cpp
// A point and the frame its coordinates are in.
struct Placed {
  FrameId frame;
  Vec3 p;
};
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[frame_10]] - `defines` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[p_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_466