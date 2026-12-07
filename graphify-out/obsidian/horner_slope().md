---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# horner_slope()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:57)

```cpp
Interval horner_slope(std::span<const Interval> c, const Interval& x) {
  const std::size_t n = c.size() - 1;
  Interval v = Interval(static_cast<double>(n)) * c[n];
  for (std::size_t i = n; i-- > 1;) {
    v = v * x + Interval(static_cast<double>(i)) * c[i];
  }
  return v;
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[roots()]] - `calls` [EXTRACTED]
- [[span_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan