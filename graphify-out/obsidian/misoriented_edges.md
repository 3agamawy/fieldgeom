---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# misoriented_edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:40)

```cpp
  std::uint32_t boundary_edges = 0;     // used by one loop only: a hole in the shell
  std::uint32_t nonmanifold_edges = 0;  // used more than twice, and not half each way
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152