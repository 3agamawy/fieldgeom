---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostic Severity"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# box_between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:55)

```cpp
inline NodeId box_between(Graph& g, Vec3 lo, Vec3 hi) {
  const Vec3 size = hi - lo;
  return moved(g, g.add(Kind::Box, {}, {size.x, size.y, size.z}), 0.5 * (lo + hi));
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[moved()]] - `calls` [EXTRACTED]
- [[part_twin()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity