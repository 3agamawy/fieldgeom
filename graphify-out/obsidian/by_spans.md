---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 324"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# by_spans

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:111)

```cpp
  // What it took.
  std::uint64_t skipped = 0;   // rays that pass through no full cell: the field was not asked
  std::uint64_t cleared = 0;   // rays that meet nothing by the equations of the pieces
  std::uint64_t by_spans = 0;  // hits whose place came from the equations
```
<!-- context:end -->

## Connections
- [[DirectView]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324