---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 218"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# Placed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Placed` · in [[scene_support.h]] · [tests/scene_support.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:97)

```cpp
// A primitive as the graph places it: a point q of its own frame is at to_world(frame, scale * q).
struct Placed {
  Shape shape;
  Params k;
  Frame3 frame;
  double scale = 1.0;
  NodeId node;
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Params_3]] - `references` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[frame_5]] - `defines` [EXTRACTED]
- [[k_1]] - `defines` [EXTRACTED]
- [[node_7]] - `defines` [EXTRACTED]
- [[placed_primitives()]] - `references` [EXTRACTED]
- [[scale_1]] - `defines` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[shape_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218