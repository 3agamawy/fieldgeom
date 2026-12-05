---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# closed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:36)

```cpp
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
  std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
  bool closed = false;                  // none of the defects above
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results