---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 385"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_385
---

# ToolBalls

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ToolBalls` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:93](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:93)

```cpp
// The ball nose is exact. The balls of the shank lie inside it, so the true clearance can be
// smaller than the one for the balls, by no more than `miss`. Few balls cannot fill the corners of
// the holder, so its balls are larger than it: near the holder the true clearance is larger than
// said, by no more than `larger`. The last balls reach into what holds the tool.
struct ToolBalls {
  std::vector<brep::brick::Ball> balls;  // empty: this is not a tool
  std::uint32_t holder = 0;              // the first ball of the holder. Their count: there is none
  double miss = 0.0;
  double larger = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[balls]] - `defines` [EXTRACTED]
- [[balls()]] - `references` [EXTRACTED]
- [[holder]] - `defines` [EXTRACTED]
- [[larger]] - `defines` [EXTRACTED]
- [[miss_1]] - `defines` [EXTRACTED]
- [[uint32_t_79]] - `references` [EXTRACTED]
- [[vector_112]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_385