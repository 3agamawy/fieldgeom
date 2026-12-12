---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 425"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_425
---

# Walls

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Walls` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:102)

```cpp
struct Walls {
  double under = 0.0;
  std::vector<ThinWall> thin;  // thinnest first
  std::uint64_t points = 0;    // points looked at
  std::uint64_t skipped = 0;   // of them, not measured: at an edge, or the field had no answer
  std::uint64_t asked = 0;
  std::string note;
};
```
<!-- context:end -->

## Connections
- [[ThinWall]] - `references` [EXTRACTED]
- [[asked_14]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[note_10]] - `defines` [EXTRACTED]
- [[points_27]] - `defines` [EXTRACTED]
- [[skipped_1]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[thin_1]] - `defines` [EXTRACTED]
- [[uint64_t_54]] - `references` [EXTRACTED]
- [[under_1]] - `defines` [EXTRACTED]
- [[vector_128]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_425