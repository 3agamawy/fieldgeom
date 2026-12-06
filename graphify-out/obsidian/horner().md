---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# horner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:50)

```cpp
Interval horner(std::span<const Interval> c, const Interval& x) {
  Interval v = c.back();
  for (std::size_t i = c.size() - 1; i-- > 0;) {
    v = v * x + c[i];
  }
  return v;
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[roots()]] - `calls` [EXTRACTED]
- [[span_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan