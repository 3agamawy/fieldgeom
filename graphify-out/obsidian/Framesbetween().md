---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames::between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames::between` · in [[frames.cpp]] · [src/process/frames.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:128)

```cpp
bool Frames::between(FrameId from, FrameId to, Link& out) const {
  if (!has(from) || !has(to)) {
    return false;
  }
  // Up from `from` to machine zero, then down to `to`. A frame is always made after its parent,
  // so the walk ends.
  IAffine map;
  for (FrameId f = from; f.v != 1; f = frames_[f.v - 1].parent) {
    map = then(map, frames_[f.v - 1].up);
  }
  std::vector<FrameId> down;
  for (FrameId f = to; f.v != 1; f = frames_[f.v - 1].parent) {
    down.push_back(f);
  }
  for (auto it = down.rbegin(); it != down.rend(); ++it) {
    map = then(map, frames_[it->v - 1].down);
  }
  out.map = map;
  out.stretch = stretch_of(map);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-has()]] - `calls` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `method` [EXTRACTED]
- [[Link_2]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[stretch_of()]] - `calls` [EXTRACTED]
- [[then()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_78