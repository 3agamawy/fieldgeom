---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 11"
location: "L163"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .surface_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface_box` · in [[reader_impl.h]] · [src/step/reader_impl.h:163](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:163)

```cpp
  // The box of the control points of a B-spline surface, which holds the surface. False after
  // reporting why there is none.
  bool surface_box(Inst surface, std::string_view face_text, Box3& out);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11