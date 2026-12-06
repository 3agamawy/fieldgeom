---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Geometry Reader"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Assembly

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Assembly` · in [[importer.h]] · [include/fieldgeom/io/importer.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:63)

```cpp
// The assembly structure as the file gives it: a graph in which a component that is used many
// times appears once. It has no cycles. A file can make the expanded tree far larger than
// itself, so the tree is never stored: visit() walks it.
struct Assembly {
  std::vector<Component> components;
  std::vector<std::uint32_t> roots;  // the components nothing else uses
};
```
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `conceptually_related_to` [INFERRED]
- [[Component]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_11]] - `references` [EXTRACTED]
- [[components_1]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[roots]] - `defines` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]
- [[visit()]] - `references` [EXTRACTED]
- [[write_assembly()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader