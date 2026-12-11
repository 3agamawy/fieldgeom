---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# incomplete_faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:41)

```cpp
  std::uint32_t nonmanifold_edges = 0;  // used more than twice, and not half each way
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
  std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152