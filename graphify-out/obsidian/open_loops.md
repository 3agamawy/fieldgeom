---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# open_loops

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:31)

```cpp
  std::uint32_t pieces = 0;             // groups of faces joined through shared edges
  std::uint32_t open_loops = 0;         // loops whose edges do not join end to start
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results