---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 426"
location: "L164"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_426
---

# Reach

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Reach` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:164](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:164)

```cpp
struct Reach {
  Vec3 way;
  std::vector<FaceReach> faces;  // sorted by the record's bits
  std::uint32_t unreached = 0;   // faces at 0%
  std::uint64_t rays = 0;        // lines followed
  std::uint64_t asked = 0;
  double lift = 0.0;
  std::string note;
};
```
<!-- context:end -->

## Connections
- [[FaceReach]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asked_15]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[faces_17]] - `defines` [EXTRACTED]
- [[lift_1]] - `defines` [EXTRACTED]
- [[note_11]] - `defines` [EXTRACTED]
- [[rays_2]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]
- [[uint64_t_54]] - `references` [EXTRACTED]
- [[unreached]] - `defines` [EXTRACTED]
- [[vector_128]] - `references` [EXTRACTED]
- [[way_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_426