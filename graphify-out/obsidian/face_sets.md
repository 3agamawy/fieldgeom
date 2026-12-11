---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 90"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# face_sets

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:112)

```cpp
  std::vector<Instr> tape;  // postfix order: the last instruction is the root
  std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;
```
<!-- context:end -->

## Connections
- [[Program]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90