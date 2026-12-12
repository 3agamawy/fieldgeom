---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::Solid` · in [[simulator.h]] · [src/api/simulator.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:31)

```cpp
  // A solid that is ready.
  struct Solid {
    std::shared_ptr<const brep::FaceSet> set;
    std::shared_ptr<const brep::Bricks> bricks;            // on the processor,
    std::vector<std::shared_ptr<gpu::BrickEngine>> cards;  // or on every card
    double slack = 0.0;
  };
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[FaceSet_21]] - `references` [EXTRACTED]
- [[Simulator]] - `contains` [EXTRACTED]
- [[bricks_1]] - `defines` [EXTRACTED]
- [[cards]] - `defines` [EXTRACTED]
- [[set_2]] - `defines` [EXTRACTED]
- [[shared_ptr_5]] - `references` [EXTRACTED]
- [[slack_1]] - `defines` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137