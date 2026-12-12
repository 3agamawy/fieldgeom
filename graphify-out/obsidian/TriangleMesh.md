---
source_file: "include/fieldgeom/io/stl.h"
type: "code"
community: "Community 104"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# TriangleMesh

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::TriangleMesh` · in [[stl.h]] · [include/fieldgeom/io/stl.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/stl.h:16)

```cpp
struct TriangleMesh {
  std::vector<Vec3> points;              // corners at the same place are one
  std::vector<std::uint32_t> triangles;  // three corners each
};
```
<!-- context:end -->

## Connections
- [[dot-Corners()_1]] - `references` [EXTRACTED]
- [[dot-Grid()]] - `references` [EXTRACTED]
- [[Corners_2]] - `references` [EXTRACTED]
- [[Grid]] - `references` [EXTRACTED]
- [[ScanJobmesh()]] - `references` [EXTRACTED]
- [[ScanRequest]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[area()]] - `references` [EXTRACTED]
- [[binary()]] - `references` [EXTRACTED]
- [[coverage()_1]] - `references` [EXTRACTED]
- [[points_2]] - `defines` [EXTRACTED]
- [[read_binary()]] - `references` [EXTRACTED]
- [[read_stl()]] - `references` [EXTRACTED]
- [[read_text()]] - `references` [EXTRACTED]
- [[refine()]] - `references` [EXTRACTED]
- [[scan_of()]] - `references` [EXTRACTED]
- [[scan_report()]] - `references` [EXTRACTED]
- [[stl.h]] - `contains` [EXTRACTED]
- [[triangle()]] - `references` [EXTRACTED]
- [[triangles]] - `defines` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]
- [[vector_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104