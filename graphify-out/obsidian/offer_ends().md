---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# offer_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:104)

```cpp
void offer_ends(const Ends& e, double& lo, double& hi, IVec3& point) {
  lo = std::min({lo, e.e0.lo(), e.e1.lo()});
  if (e.e0.hi() < hi) {
    hi = e.e0.hi();
    point = e.p0;
  }
  if (e.e1.hi() < hi) {
    hi = e.e1.hi();
    point = e.p1;
  }
}
```
<!-- context:end -->

## Connections
- [[Ends]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan