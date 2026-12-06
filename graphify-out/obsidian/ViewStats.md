---
source_file: "apps/fg/view.h"
type: "code"
community: "View Page Builder"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# ViewStats

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::ViewStats` · in [[view.h]] · [apps/fg/view.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:23)

```cpp
struct ViewStats {
  double chord_tolerance = 0.0;       // mm: curved edges are drawn within this of the curve
  std::uint64_t edges = 0;            // of all parts, each counted once
  std::uint64_t edges_not_drawn = 0;  // listed in the page and shown as a chord between ends
  std::uint64_t segments = 0;         // straight pieces, of all parts, each part counted once
  std::uint64_t instances = 0;        // how often a part is placed
  bool instances_complete = true;     // false: the assembly has more than the page holds
};
```
<!-- context:end -->

## Connections
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - `conceptually_related_to` [INFERRED]
- [[chord_tolerance_1]] - `defines` [EXTRACTED]
- [[edges_3]] - `defines` [EXTRACTED]
- [[edges_not_drawn]] - `defines` [EXTRACTED]
- [[instances_3]] - `defines` [EXTRACTED]
- [[instances_complete]] - `defines` [EXTRACTED]
- [[segments]] - `defines` [EXTRACTED]
- [[uint64_t_11]] - `references` [EXTRACTED]
- [[view.h]] - `contains` [EXTRACTED]
- [[view_model_json()]] - `references` [EXTRACTED]
- [[view_page()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder