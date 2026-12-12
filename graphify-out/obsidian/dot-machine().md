---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 146"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .machine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::machine` · in [[frames.h]] · [include/fieldgeom/process/frames.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:48)

```cpp
  Frames();  // holds one frame: machine zero
  static constexpr FrameId machine() { return {1}; }
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[Stockfield()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146