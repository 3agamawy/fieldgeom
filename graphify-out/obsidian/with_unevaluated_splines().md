---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostics Counts"
location: "L50"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Diagnostics_Counts
---

# with_unevaluated_splines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:50)

```cpp
// The model with every freeform surface made one that is not evaluated: a B-spline surface by a
// degree above the highest that is, a swept one by taking its curve away.
inline fg::brep::Model with_unevaluated_splines(fg::brep::Model m) {
  for (fg::brep::BSplineSurface& s : m.spline_surfaces) {
    s.degree_u = fg::brep::kMaxSurfaceDegree + 1;
  }
  for (fg::brep::Surface& s : m.surfaces) {
    s.curve = fg::brep::kNoIndex;
  }
  return m;
}
```
<!-- context:end -->

## Connections
- [[Model_21]] - `references` [EXTRACTED]
- [[TEST()_52]] - `calls` [INFERRED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[TEST()_41]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Diagnostics_Counts