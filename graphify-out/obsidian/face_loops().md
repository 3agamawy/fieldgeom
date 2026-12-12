---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 237"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_237
---

# face_loops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:238](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:238)

```cpp
inline LoopPoints face_loops(const brep::Model& m, const brep::Face& face, int per_edge) {
  LoopPoints out;
  for (const brep::Loop& loop : face.loops) {
    out.push_back(loop_points(m, loop, per_edge));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Face_16]] - `references` [EXTRACTED]
- [[LoopPoints]] - `references` [EXTRACTED]
- [[Model_20]] - `references` [EXTRACTED]
- [[TEST()_29]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[loop_points()]] - `calls` [EXTRACTED]
- [[to_boundary()]] - `calls` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_237