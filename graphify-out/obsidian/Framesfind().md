---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::find` · in [[frames.cpp]] · [src/process/frames.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:108)

```cpp
FrameId Frames::find(std::string_view name) const {
  for (std::size_t i = 0; i < frames_.size(); ++i) {
    if (frames_[i].name == name) return FrameId{static_cast<std::uint32_t>(i + 1)};
  }
  return FrameId{0};
}
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[string_view_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78