---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 104"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# entries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:25)

```cpp
  // No answer's bound is more than most_error + 3 allow: below 0.001 mm, the pass mark of step 4.
  double most_error = 6.5e-4;  // the largest arithmetic error a cell may have, in mm
  double allow = 1e-4;         // what a decision right beside a face's boundary may add, in mm
  std::uint32_t entries = 8;   // a cell with more work than this is split,
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104