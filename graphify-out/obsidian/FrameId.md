---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 78"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# FrameId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::FrameId` · in [[frames.h]] · [include/fieldgeom/process/frames.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:28)

```cpp
struct FrameId {
  std::uint32_t v = 0;  // 0: no frame
  friend constexpr bool operator==(const FrameId&, const FrameId&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-frame()_4]] - `references` [EXTRACTED]
- [[dot-has()]] - `references` [EXTRACTED]
- [[dot-machine()]] - `references` [EXTRACTED]
- [[Cut]] - `references` [EXTRACTED]
- [[FramedField]] - `references` [EXTRACTED]
- [[Framesadd()]] - `references` [EXTRACTED]
- [[Framesbetween()]] - `references` [EXTRACTED]
- [[Frameschain()]] - `references` [EXTRACTED]
- [[Framesfind()]] - `references` [EXTRACTED]
- [[Framesmove()]] - `references` [EXTRACTED]
- [[Framesname()]] - `references` [EXTRACTED]
- [[Framesparent()]] - `references` [EXTRACTED]
- [[One_1]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[Rig]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[StockStock()]] - `references` [EXTRACTED]
- [[Stockcut()]] - `references` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[points_in()]] - `references` [EXTRACTED]
- [[uint32_t_109]] - `references` [EXTRACTED]
- [[v_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78