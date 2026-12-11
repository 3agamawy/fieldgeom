---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# genus

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:51)

```cpp
  // Number of handles (0 for a ball, 1 for a ring). -1: not defined, because the shell is not
  // closed, touches itself, or has counts that describe no closed surface. Each face is taken to be
  // a patch without handles of its own, which holds whenever every closed surface carries a seam.
  // The one exception that is recognized is a whole torus without edges.
  std::int32_t genus = -1;
```
<!-- context:end -->

## Connections
- [[ShellCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152