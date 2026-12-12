---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::name` · in [[frames.cpp]] · [src/process/frames.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:104)

```cpp
std::string Frames::name(FrameId frame) const {
  return has(frame) ? frames_[frame.v - 1].name : "frame #" + std::to_string(frame.v);
}
```
<!-- context:end -->

## Connections
- [[dot-has()]] - `calls` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[string_139]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78