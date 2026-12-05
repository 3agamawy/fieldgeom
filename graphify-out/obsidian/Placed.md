---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Assembly Data Model"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Data_Model
---

# Placed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Placed` · in [[importer.h]] · [include/fieldgeom/io/importer.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:70)

```cpp
// One node of the expanded tree. `path` holds the occurrences from the root down to the node and
// is empty for a root itself.
struct Placed {
  std::uint32_t component = 0;
  Transform to_root;
  std::vector<const Occurrence*> path;
};
```
<!-- context:end -->

## Connections
- [[Occurrence]] - `references` [EXTRACTED]
- [[Transform_1]] - `references` [EXTRACTED]
- [[component_2]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[path_1]] - `defines` [EXTRACTED]
- [[to_root]] - `defines` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[vector_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Data_Model