---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::find` · in [[frames.h]] · [include/fieldgeom/process/frames.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:58)

```cpp
  std::string name(FrameId frame) const;  // "frame #n" for one that does not exist
  FrameId find(std::string_view name) const;
```
<!-- context:end -->

## Connections
- [[Frames]] - `method` [EXTRACTED]
- [[Framesadd()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78