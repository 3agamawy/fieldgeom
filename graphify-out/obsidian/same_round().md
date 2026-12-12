---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# same_round()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:59)

```cpp
bool same_round(const Round& a, const Round& b, double tol) {
  if (!same_axis(a, b, tol)) return false;
  if (std::abs(a.k - slope_along(a, b)) > 1e-9 * (1.0 + std::abs(a.k))) return false;
  return std::abs(a.radius(a.along(b.o)) - b.r0) <= tol;
}
```
<!-- context:end -->

## Connections
- [[dot-group()]] - `calls` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[same_axis()]] - `calls` [EXTRACTED]
- [[slope_along()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306