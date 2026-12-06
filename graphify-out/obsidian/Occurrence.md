---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Community 100"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_100
---

# Occurrence

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Occurrence` · in [[importer.h]] · [include/fieldgeom/io/importer.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:45)

```cpp
// One use of a component inside another.
struct Occurrence {
  std::uint32_t component = 0;  // index into Assembly::components
  Transform to_parent;          // component coordinates to parent coordinates, millimetres
  std::string name;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[Component]] - `references` [EXTRACTED]
- [[Placed]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[Transform_2]] - `references` [EXTRACTED]
- [[component_1]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[name_1]] - `defines` [EXTRACTED]
- [[source_1]] - `defines` [EXTRACTED]
- [[string]] - `references` [EXTRACTED]
- [[to_parent]] - `defines` [EXTRACTED]
- [[uint32_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_100