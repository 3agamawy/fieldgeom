---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Geometry Reader"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Component

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Component` · in [[importer.h]] · [include/fieldgeom/io/importer.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:53)

```cpp
// A product, or a shape that is placed somewhere without being a product.
struct Component {
  std::string name;
  std::int32_t part = -1;  // index into ImportResult::parts. -1: it has no solid of its own
  std::vector<Occurrence> children;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[dot-at()]] - `references` [EXTRACTED]
- [[Assembly]] - `references` [EXTRACTED]
- [[Occurrence]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[children]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[int32_t]] - `references` [EXTRACTED]
- [[name_20]] - `defines` [EXTRACTED]
- [[part_7]] - `defines` [EXTRACTED]
- [[source_9]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader