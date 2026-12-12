---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .chain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::chain` · in [[frames.h]] · [include/fieldgeom/process/frames.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:64)

```cpp
  // The frames from machine zero down to `frame`, the outermost first, each as it is placed in
  // the one before it. Empty for machine zero.
  std::vector<Frame3> chain(FrameId frame) const;
```
<!-- context:end -->

## Connections
- [[Frames]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78