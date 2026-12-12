---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 258"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# faces_from

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:89)

```cpp
  double round = 0.0;                     // how much of the way round the wall goes, 0 to 1
  std::vector<std::uint32_t> faces;       // the wall: indices into Model::faces, increasing
  std::vector<std::uint32_t> faces_from;  // the faces on the other side of the rim at `from`
```
<!-- context:end -->

## Connections
- [[RoundFeature]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258