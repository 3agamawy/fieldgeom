---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 258"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:88)

```cpp
  bool through = false;                   // a hole: open at both ends
  double round = 0.0;                     // how much of the way round the wall goes, 0 to 1
  std::vector<std::uint32_t> faces;       // the wall: indices into Model::faces, increasing
```
<!-- context:end -->

## Connections
- [[RoundFeature]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258