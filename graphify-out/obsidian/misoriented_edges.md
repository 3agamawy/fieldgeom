---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# misoriented_edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:34)

```cpp
  std::uint32_t boundary_edges = 0;     // used by one loop only: a hole in the shell
  std::uint32_t nonmanifold_edges = 0;  // used more than twice
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results