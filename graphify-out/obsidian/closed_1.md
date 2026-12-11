---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# closed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:42)

```cpp
  std::uint32_t misoriented_edges = 0;  // used twice in the same direction
  std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
  bool closed = false;                  // none of the defects above
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152