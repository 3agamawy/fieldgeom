---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 180"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# RayHit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::RayHit` · in [[query.h]] · [include/fieldgeom/query/query.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:40)

```cpp
// Where a ray first meets the surface: what a click in a picture asks.
struct RayHit {
  bool hit = false;
  // True: nothing of the surface was passed on the way. False: part of the way leads through a
  // region where nothing certain is known. Without a hit, `t` says how far it was followed.
  bool certain = true;
  bool started_inside = false;  // the ray starts in the material: the hit is its start
  double t = 0.0;               // how far along the ray, mm
  Vec3 point;
  double within = 0.0;  // the surface is no farther from `point` than this, mm
  eval::Sample sample;  // the field there
  std::uint32_t steps = 0;
};
```
<!-- context:end -->

## Connections
- [[Sample_16]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[certain]] - `defines` [EXTRACTED]
- [[hit_2]] - `defines` [EXTRACTED]
- [[judged()]] - `references` [EXTRACTED]
- [[point_5]] - `defines` [EXTRACTED]
- [[query.h]] - `contains` [EXTRACTED]
- [[ray_cast()]] - `references` [EXTRACTED]
- [[sample_17]] - `defines` [EXTRACTED]
- [[started_inside]] - `defines` [EXTRACTED]
- [[steps_1]] - `defines` [EXTRACTED]
- [[t_3]] - `defines` [EXTRACTED]
- [[truth_of()]] - `references` [EXTRACTED]
- [[uint32_t_28]] - `references` [EXTRACTED]
- [[within]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180