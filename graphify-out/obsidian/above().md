---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# above()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:45)

```cpp
// The side of the plane a vertex is on. A vertex too close to tell is put on the positive side,
// and since the same vertex point is used for every edge that ends there, all of them see it on
// that side. That is what keeps the count of crossings consistent around a loop.
bool above(const Interval& g, bool& unsure) {
  if (g.lo() > 0.0) {
    return true;
  }
  if (!(g.hi() < 0.0)) {
    unsure = true;
    return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry