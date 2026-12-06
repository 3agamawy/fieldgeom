---
source_file: "apps/fg/view.h"
type: "code"
community: "View Page Builder"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# instances_complete

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.h]] · [apps/fg/view.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:29)

```cpp
  std::uint64_t segments = 0;         // straight pieces, of all parts, each part counted once
  std::uint64_t instances = 0;        // how often a part is placed
  bool instances_complete = true;     // false: the assembly has more than the page holds
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder