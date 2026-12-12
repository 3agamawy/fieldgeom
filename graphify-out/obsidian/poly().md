---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Community 30"
location: "L273"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# poly()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:273](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:273)

```cpp
double poly(const std::vector<double>& c, double x) {
  double v = 0.0;
  for (std::size_t i = c.size(); i-- > 0;) {
    v = v * x + c[i];
  }
  return v;
}
```
<!-- context:end -->

## Connections
- [[TEST()_26]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[vector_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30