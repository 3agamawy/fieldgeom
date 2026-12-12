---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# Frames

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Frames` · in [[frames.h]] · [include/fieldgeom/process/frames.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:45)

```cpp
class Frames {
 public:
  Frames();  // holds one frame: machine zero
  static constexpr FrameId machine() { return {1}; }

  // A new frame, placed in `parent`: `placed` gives its origin and its three axes in the
  // parent's coordinates. No frame (v == 0), with `why` filled in, when the parent does not
  // exist, the name is empty or taken, or the axes are not of unit length, perpendicular and
  // right-handed within 1e-9.
  FrameId add(std::string name, FrameId parent, const Frame3& placed, std::string* why = nullptr);

  bool has(FrameId frame) const { return frame.v >= 1 && frame.v <= frames_.size(); }
  std::string name(FrameId frame) const;  // "frame #n" for one that does not exist
  FrameId find(std::string_view name) const;
  FrameId parent(FrameId frame) const;
  std::size_t size() const { return frames_.size(); }

  // The frames from machine zero down to `frame`, the outermost first, each as it is placed in
  // the one before it. Empty for machine zero.
  std::vector<Frame3> chain(FrameId frame) const;

  // The transform from `from` to `to`. False when one of them does not exist.
  bool between(FrameId from, FrameId to, Link& out) const;
  // The point in the coordinates of `to`: a box that contains it.
  bool move(const Placed& point, FrameId to, IVec3& out) const;

 private:
  struct One {
    std::string name;
    FrameId parent;
    Frame3 placed;
    IAffine down;  // parent -> this frame
    IAffine up;    // this frame -> parent
  };
  std::vector<One> frames_;  // frame v is entry v - 1
};
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `method` [EXTRACTED]
- [[dot-between()]] - `method` [EXTRACTED]
- [[dot-chain()]] - `method` [EXTRACTED]
- [[dot-find()_3]] - `method` [EXTRACTED]
- [[dot-frames()]] - `references` [EXTRACTED]
- [[dot-has()]] - `method` [EXTRACTED]
- [[dot-machine()]] - `method` [EXTRACTED]
- [[dot-move()]] - `method` [EXTRACTED]
- [[dot-name()_1]] - `method` [EXTRACTED]
- [[dot-parent()]] - `method` [EXTRACTED]
- [[dot-size()_7]] - `method` [EXTRACTED]
- [[Framesadd()]] - `method` [EXTRACTED]
- [[Framesbetween()]] - `method` [EXTRACTED]
- [[Frameschain()]] - `method` [EXTRACTED]
- [[Framesfind()]] - `method` [EXTRACTED]
- [[Framesmove()]] - `method` [EXTRACTED]
- [[Framesname()]] - `method` [EXTRACTED]
- [[Framesparent()]] - `method` [EXTRACTED]
- [[One_1]] - `contains` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[StockStock()]] - `references` [EXTRACTED]
- [[Stockprogram()]] - `references` [INFERRED]
- [[TEST()_25]] - `references` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[frames_]] - `defines` [EXTRACTED]
- [[probe()_3]] - `references` [EXTRACTED]
- [[vector_158]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78