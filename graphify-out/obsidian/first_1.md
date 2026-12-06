---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:97)

```cpp
  std::uint32_t child[2] = {kNoIndex, kNoIndex};  // kNoIndex: a leaf
  std::uint32_t first = 0;                        // leaf: its faces are order[first .. first+count)
```
<!-- context:end -->

## Connections
- [[Node_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader