---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L79"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# rad()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:79)

```cpp
// A radius r such that every point of the box is within r of its mid().
inline double rad(const IVec3& a) {
  const Interval r =
      sqrt(sqr(Interval(a.x.rad())) + sqr(Interval(a.y.rad())) + sqr(Interval(a.z.rad())));
  return r.hi();
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[expect_nearest()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry