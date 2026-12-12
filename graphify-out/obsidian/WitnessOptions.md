---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 246"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# WitnessOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::WitnessOptions` · in [[witness.h]] · [include/fieldgeom/view/witness.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:83)

```cpp
struct WitnessOptions {
  double spacing = 0.0;            // the side of a cell, mm. 0: as CellOptions::size
  double tolerance = 0.0;          // how far a witness may be from the surface, mm. 0: spacing / 64
  double within_mm = 0.0;          // eval::EvalOptions::within_mm
  std::uint64_t most = 4'000'000;  // cells
  std::uint32_t levels = 0;        // CellOptions::levels
  // Find where the piece of each point ends (Witness::ends), and let a witness on an edge take
  // the face of one side. false: the points as the field names them, without ends, for a caller
  // that counts or measures with the points and does not draw them: the field is asked less.
  // A cache is filled again with the value it was made with.
  bool pieces = true;
};
```
<!-- context:end -->

## Connections
- [[WitnessRequest]] - `references` [EXTRACTED]
- [[cell_options()]] - `references` [EXTRACTED]
- [[levels_2]] - `defines` [EXTRACTED]
- [[most_2]] - `defines` [EXTRACTED]
- [[pieces_7]] - `defines` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[spacing_1]] - `defines` [EXTRACTED]
- [[tolerance_3]] - `defines` [EXTRACTED]
- [[tolerance_of()]] - `references` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]
- [[within_mm_2]] - `defines` [EXTRACTED]
- [[witness.h]] - `contains` [EXTRACTED]
- [[witnesses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246