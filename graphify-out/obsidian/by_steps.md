---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 324"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# by_steps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:112)

```cpp
  std::uint64_t cleared = 0;   // rays that meet nothing by the equations of the pieces
  std::uint64_t by_spans = 0;  // hits whose place came from the equations
  std::uint64_t by_steps = 0;  // hits found step by step
```
<!-- context:end -->

## Connections
- [[DirectView]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324