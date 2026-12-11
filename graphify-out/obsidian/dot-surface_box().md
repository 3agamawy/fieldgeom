---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 7"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# .surface_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface_box` · in [[reader_impl.h]] · [src/step/reader_impl.h:172](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:172)

```cpp
  // The control points and weights of a B-spline surface, and the box that holds the surface.
  // False after reporting why there is none.
  bool surface_box(Inst surface, std::string_view face_text, brep::BSplineSurface& data, Box3& out);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readersurface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7