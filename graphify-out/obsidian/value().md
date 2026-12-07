---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:87)

```cpp
Interval value(const Interval* c, int n, double t) {
  Interval b[kMaxPoly + 1];
  std::copy(c, c + n + 1, b);
  const Interval at(t);
  const Interval rest = Interval(1.0) - at;
  for (int r = 1; r <= n; ++r) {
    for (int i = 0; i + r <= n; ++i) {
      b[i] = rest * b[i] + at * b[i + 1];
    }
  }
  return b[0];
}
```
<!-- context:end -->

## Connections
- [[dot-one_root()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan