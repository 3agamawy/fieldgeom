---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 104"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# BrickOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BrickOptions` · in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:20)

```cpp
struct BrickOptions {
  double margin = 0.25;  // how far the cube reaches past the solid, as a part of its size
  // No answer's bound is more than most_error + 3 allow: below 0.001 mm, the pass mark of step 4.
  double most_error = 6.5e-4;  // the largest arithmetic error a cell may have, in mm
  double allow = 1e-4;         // what a decision right beside a face's boundary may add, in mm
  std::uint32_t entries = 8;   // a cell with more work than this is split,
  double worth = 3e-5;         // if its share of the cube times its work is more than this
  int deepest = 12;            // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: each of the 64 tasks gets a sixteenth of it
  unsigned threads = 1;
};
```
<!-- context:end -->

## Connections
- [[Settings]] - `references` [EXTRACTED]
- [[Shared]] - `references` [EXTRACTED]
- [[allow]] - `defines` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells]] - `defines` [EXTRACTED]
- [[deepest]] - `defines` [EXTRACTED]
- [[entries]] - `defines` [EXTRACTED]
- [[margin]] - `defines` [EXTRACTED]
- [[most_error]] - `defines` [EXTRACTED]
- [[threads]] - `defines` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]
- [[worth]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104