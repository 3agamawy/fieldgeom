---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L253"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# poly()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:253](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:253)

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
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers