---
source_file: "apps/fg/view.h"
type: "code"
community: "View Page Builder"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# segments

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.h]] · [apps/fg/view.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:21)

```cpp
  std::uint64_t edges = 0;            // of all parts, each counted once
  std::uint64_t edges_not_drawn = 0;  // listed in the page and shown as a chord between ends
  std::uint64_t segments = 0;         // straight pieces, of all parts, each part counted once
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder