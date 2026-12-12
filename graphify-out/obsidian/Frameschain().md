---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::chain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::chain` · in [[frames.cpp]] · [src/process/frames.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:119)

```cpp
std::vector<Frame3> Frames::chain(FrameId frame) const {
  std::vector<Frame3> out;
  for (FrameId f = frame; has(f) && f.v != 1; f = frames_[f.v - 1].parent) {
    out.push_back(frames_[f.v - 1].placed);
  }
  std::reverse(out.begin(), out.end());
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-has()]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[vector_159]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78