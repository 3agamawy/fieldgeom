---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# shared_edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:45)

```cpp
  // Used four times or more, half each way: the surface touches itself along the edge. Not a
  // defect: inside and outside are as clear there as at any other edge.
  std::uint32_t shared_edges = 0;
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152