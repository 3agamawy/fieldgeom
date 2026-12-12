---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 258"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# faces_to

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:90)

```cpp
  std::vector<std::uint32_t> faces;       // the wall: indices into Model::faces, increasing
  std::vector<std::uint32_t> faces_from;  // the faces on the other side of the rim at `from`
  std::vector<std::uint32_t> faces_to;
```
<!-- context:end -->

## Connections
- [[RoundFeature]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258