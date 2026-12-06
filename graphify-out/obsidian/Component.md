---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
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
- [[name_12]] - `defines` [EXTRACTED]
- [[part_3]] - `defines` [EXTRACTED]
- [[source_3]] - `defines` [EXTRACTED]
- [[string_25]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer