---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "View Page Builder"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# nonmanifold_edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:33)

```cpp
  std::uint32_t open_loops = 0;         // loops whose edges do not join end to start
  std::uint32_t boundary_edges = 0;     // used by one loop only: a hole in the shell
  std::uint32_t nonmanifold_edges = 0;  // used more than twice
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder