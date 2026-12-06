---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# extent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:66)

```cpp
double extent(double a, double b, double xi, double yi) {
  return sqrt(sqr(Interval(a) * Interval(xi)) + sqr(Interval(b) * Interval(yi))).hi();
}
```
<!-- context:end -->

## Connections
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types