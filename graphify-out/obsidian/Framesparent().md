---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::parent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::parent` · in [[frames.cpp]] · [src/process/frames.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:115)

```cpp
FrameId Frames::parent(FrameId frame) const {
  return has(frame) ? frames_[frame.v - 1].parent : FrameId{0};
}
```
<!-- context:end -->

## Connections
- [[dot-has()]] - `calls` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78