---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 409"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_409
---

# Clearance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Clearance` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:61)

```cpp
struct Clearance {
  Relation relation = Relation::Unknown;
  // least <= the true least distance between the two bodies <= most. Apart and Touching only.
  double least = 0.0;
  double most = 0.0;
  Vec3 on_a;  // two points, one on each body, that are `most` apart or less
  Vec3 on_b;
  Vec3 inside_both;      // Cutting: a point that is certainly inside both
  bool reached = false;  // the interval is no wider than the tolerance asked
  std::uint64_t asked = 0;
  std::string note;
};
```
<!-- context:end -->

## Connections
- [[Relation_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asked_13]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[inside_both]] - `defines` [EXTRACTED]
- [[least_2]] - `defines` [EXTRACTED]
- [[most_5]] - `defines` [EXTRACTED]
- [[note_9]] - `defines` [EXTRACTED]
- [[on_a]] - `defines` [EXTRACTED]
- [[on_b]] - `defines` [EXTRACTED]
- [[reached_1]] - `defines` [EXTRACTED]
- [[relation_2]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[uint64_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_409