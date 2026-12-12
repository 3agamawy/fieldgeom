---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 431"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_431
---

# Stands

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::Stands` · in [[simulator.h]] · [src/api/simulator.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:38)

```cpp
  // One that stands somewhere.
  struct Stands {
    std::shared_ptr<const compile::Program> program;
    std::uint32_t leaf = 0;
    std::uint32_t what = 0;
    const brep::FaceSet* set = nullptr;
    Frame3 at;
  };
```
<!-- context:end -->

## Connections
- [[dot-place()]] - `references` [EXTRACTED]
- [[dot-prepare()]] - `references` [EXTRACTED]
- [[FaceSet_22]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Simulator]] - `contains` [EXTRACTED]
- [[at_31]] - `defines` [EXTRACTED]
- [[leaf_18]] - `defines` [EXTRACTED]
- [[program_14]] - `defines` [EXTRACTED]
- [[set_10]] - `defines` [EXTRACTED]
- [[shared_ptr_5]] - `references` [EXTRACTED]
- [[uint32_t_89]] - `references` [EXTRACTED]
- [[what_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_431