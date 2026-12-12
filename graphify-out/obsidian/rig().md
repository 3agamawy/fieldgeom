---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 276"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_276
---

# rig()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames_test.cpp]] · [tests/frames_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:39)

```cpp
Rig rig(const Vec3& away, double turn, double tilt) {
  Frames frames;
  const FrameId fixture = frames.add("fixture", Frames::machine(), about_z(away, turn));
  const FrameId stock_frame = frames.add("stock", fixture, about_z({120.0, 40.0, 15.0}, turn / 3));
  const FrameId work = frames.add("work", stock_frame, about_x({20.0, 20.0, 40.0}, tilt));
  graph::Graph g;
  const graph::NodeId root = test::cube(g, 40.0);
  Rig s{process::Stock(frames, stock_frame, g, root), stock_frame, work};
  // Programmed in the work frame: its origin is the middle of the top of the cube.
  s.stock.cut(
      sweep::ball_end(3.0, 40.0),
      {{{-30, -6, -2}, {30, -6, -2}}, {{30, -6, -2}, {30, 4, -3}}, {{30, 4, -3}, {-30, 4, -3}}},
      work);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Rig]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[about_x()]] - `calls` [EXTRACTED]
- [[about_z()]] - `calls` [EXTRACTED]
- [[frames_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_276