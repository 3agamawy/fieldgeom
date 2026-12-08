---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L291"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# prim

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:291](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:291)

```cpp
  FG_HD_MEMBER prim::formula::Point centre(const Ball& b, float& off) const {
    const prim::formula::V p{at[0] + (turn[0] * b.x + turn[1] * b.y + turn[2] * b.z),
                             at[1] + (turn[3] * b.x + turn[4] * b.y + turn[5] * b.z),
                             at[2] + (turn[6] * b.x + turn[7] * b.y + turn[8] * b.z)};
    off = 5.0e-7F * (size(b.x) + size(b.y) + size(b.z)) +
          1.3e-7F * (size(p.x) + size(p.y) + size(p.z));
    return {p, {0.0F, 0.0F, 0.0F}};
  }
```
<!-- context:end -->

## Connections
- [[QuickPlace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111