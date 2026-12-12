---
source_file: "src/view/camera.cpp"
type: "code"
community: "Community 410"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_410
---

# Axes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[camera.cpp]] · [src/view/camera.cpp:10](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/camera.cpp:10)

```cpp
struct Axes {
  Vec3 forward;
  Vec3 right;
  Vec3 up;
  bool ok = false;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[axes()]] - `references` [EXTRACTED]
- [[camera.cpp]] - `contains` [EXTRACTED]
- [[forward_2]] - `defines` [EXTRACTED]
- [[ok_6]] - `defines` [EXTRACTED]
- [[right_1]] - `defines` [EXTRACTED]
- [[up_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_410