---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 400"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_400
---

# DfmRequest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmRequest` · in [[checks.h]] · [include/fieldgeom/api/checks.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:59)

```cpp
struct DfmRequest {
  DfmCheck check = DfmCheck::Walls;
  double under = 0.0;        // walls: what is thinner than this is listed, mm
  double tool_radius = 0.0;  // corners: the radius of the endmill, mm
  // corners: the axis of the tool. reach: the direction the tool comes from, pointing away
  // from the part.
  Vec3 way{0.0, 0.0, 1.0};
  // Of the points the part is looked at. 0: the longest side of its box divided by 96. What is
  // smaller than the spacing can be missed: the answer states the spacing it used.
  double spacing = 0.0;
  dfm::ReachOptions reach;
  dfm::ClearanceOptions clearance;
  // clearance: the other body. reach: what stands in the way beside the part (a fixture). Null:
  // nothing.
  std::shared_ptr<const Scene> other;
};
```
<!-- context:end -->

## Connections
- [[ClearanceOptions]] - `references` [EXTRACTED]
- [[DfmCheck]] - `references` [EXTRACTED]
- [[ReachOptions]] - `references` [EXTRACTED]
- [[Scene_32]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[check_5]] - `defines` [EXTRACTED]
- [[checks.h]] - `contains` [EXTRACTED]
- [[clearance_4]] - `defines` [EXTRACTED]
- [[other_4]] - `defines` [EXTRACTED]
- [[reach_11]] - `defines` [EXTRACTED]
- [[shared_ptr_46]] - `references` [EXTRACTED]
- [[spacing_4]] - `defines` [EXTRACTED]
- [[tool_radius]] - `defines` [EXTRACTED]
- [[under]] - `defines` [EXTRACTED]
- [[way_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_400