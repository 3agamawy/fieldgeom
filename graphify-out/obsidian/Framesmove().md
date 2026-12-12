---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::move` · in [[frames.cpp]] · [src/process/frames.cpp:150](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:150)

```cpp
bool Frames::move(const Placed& point, FrameId to, IVec3& out) const {
  Link link;
  if (!between(point.frame, to, link)) {
    return false;
  }
  out = point.frame == to ? IVec3(point.p) : link.map.apply(IVec3(point.p));
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-apply()_1]] - `calls` [INFERRED]
- [[dot-between()]] - `calls` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Placed_13]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78