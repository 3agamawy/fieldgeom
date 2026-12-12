---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::add` · in [[frames.h]] · [include/fieldgeom/process/frames.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:54)

```cpp
  // A new frame, placed in `parent`: `placed` gives its origin and its three axes in the
  // parent's coordinates. No frame (v == 0), with `why` filled in, when the parent does not
  // exist, the name is empty or taken, or the axes are not of unit length, perpendicular and
  // right-handed within 1e-9.
  FrameId add(std::string name, FrameId parent, const Frame3& placed, std::string* why = nullptr);
```
<!-- context:end -->

## Connections
- [[Frames]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78