---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 391"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_391
---

# relative()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:38)

```cpp
double relative(double got, double want) {
  return want == 0.0 ? std::abs(got) : std::abs(got - want) / std::abs(want);
}
```
<!-- context:end -->

## Connections
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[TEST()_34]] - `calls` [EXTRACTED]
- [[curvature_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_391