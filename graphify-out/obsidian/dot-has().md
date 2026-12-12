---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .has()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::has` · in [[frames.h]] · [include/fieldgeom/process/frames.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:56)

```cpp
  bool has(FrameId frame) const { return frame.v >= 1 && frame.v <= frames_.size(); }
```
<!-- context:end -->

## Connections
- [[dot-size()_7]] - `calls` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[Framesadd()]] - `calls` [EXTRACTED]
- [[Framesbetween()]] - `calls` [EXTRACTED]
- [[Frameschain()]] - `calls` [EXTRACTED]
- [[Framesname()]] - `calls` [EXTRACTED]
- [[Framesparent()]] - `calls` [EXTRACTED]
- [[Stockcut()]] - `calls` [INFERRED]
- [[probe()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_78