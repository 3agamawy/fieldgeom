---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 154"
location: "L226"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# face_loops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:226](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:226)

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
- [[Face_9]] - `references` [EXTRACTED]
- [[LoopPoints]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[loop_points()]] - `calls` [EXTRACTED]
- [[to_boundary()]] - `calls` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154