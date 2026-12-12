---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 251"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# Link

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Link` · in [[frames.h]] · [include/fieldgeom/process/frames.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:34)

```cpp
// The transform from the coordinates of one frame to those of another.
struct Link {
  IAffine map;            // contains the map the frames state
  Interval stretch{1.0};  // a length after the map is a length before it times a factor in here
};
```
<!-- context:end -->

## Connections
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[map_17]] - `defines` [EXTRACTED]
- [[stretch_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251