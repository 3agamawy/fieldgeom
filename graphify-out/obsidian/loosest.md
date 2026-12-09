---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# loosest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:79)

```cpp
  // The edges of the solid with the largest gaps, largest first, at most kLoosestSeams. Edges
  // with a gap below kSeamFloor, or that could not be measured, are not listed.
  std::vector<Seam> loosest;
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61