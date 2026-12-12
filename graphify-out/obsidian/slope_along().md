---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# slope_along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:53)

```cpp
// The other's slope, counted along a's axis.
double slope_along(const Round& a, const Round& b) { return dot(a.z, b.z) < 0.0 ? -b.k : b.k; }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[same_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306