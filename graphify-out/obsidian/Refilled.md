---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 384"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# Refilled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Refilled` · in [[witness.h]] · [include/fieldgeom/view/witness.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:118)

```cpp
struct Refilled {
  bool done = false;          // false: cancelled or too many cells. The cache is as it was
  std::uint64_t cells = 0;    // cells that were filled again
  std::uint64_t dropped = 0;  // witnesses that were thrown away
  std::uint64_t made = 0;     // witnesses that were made
  std::uint64_t asked = 0;    // points the field was asked about for it
};
```
<!-- context:end -->

## Connections
- [[WitnessJobImpl]] - `references` [EXTRACTED]
- [[WitnessJobrefilled()]] - `references` [EXTRACTED]
- [[asked_10]] - `defines` [EXTRACTED]
- [[cells_7]] - `defines` [EXTRACTED]
- [[done_1]] - `defines` [EXTRACTED]
- [[dropped_1]] - `defines` [EXTRACTED]
- [[made_2]] - `defines` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]
- [[witness.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384