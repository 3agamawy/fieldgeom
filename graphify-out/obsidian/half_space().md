---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 144"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# half_space()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:69)

```cpp
// The points with dot(p - at, normal) <= 0.
inline NodeId half_space(Graph& g, Vec3 at, Vec3 normal) {
  return g.add(Kind::Plane, {}, {normal.x, normal.y, normal.z, dot(normal, at)});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144