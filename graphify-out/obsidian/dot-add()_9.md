---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L213"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Later::add` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:213](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:213)

```cpp
  FG_HD_MEMBER void add(std::uint32_t i, float clearance) {
    floor = smaller(floor, clearance);
    for (std::uint32_t k = 0; k < kMost; ++k) {  // no index that the GPU would need memory for
      if (k == count) {
        ball[k] = i;
        least[k] = clearance;
      }
    }
    ++count;
  }
```
<!-- context:end -->

## Connections
- [[FG_HD_MEMBER]] - `references` [EXTRACTED]
- [[Later]] - `method` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111