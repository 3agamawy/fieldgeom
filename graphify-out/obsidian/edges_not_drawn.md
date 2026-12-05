---
source_file: "apps/fg/view.h"
type: "code"
community: "View Page Builder"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# edges_not_drawn

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.h]] · [apps/fg/view.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:20)

```cpp
  double chord_tolerance = 0.0;       // mm: curved edges are drawn within this of the curve
  std::uint64_t edges = 0;            // of all parts, each counted once
  std::uint64_t edges_not_drawn = 0;  // listed in the page and shown as a chord between ends
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder