---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# genus

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:41)

```cpp
  // Number of handles (0 for a ball, 1 for a ring). -1: not defined, because the shell is not
  // closed or its counts do not describe a closed surface. Each face is taken to be a patch
  // without handles of its own, which holds whenever every closed surface carries a seam. The
  // one exception that is recognized is a whole torus without edges.
  std::int32_t genus = -1;
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results