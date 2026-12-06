---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# exact_product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:73)

```cpp
Exact exact_product(double x, double y) {
  const double p = x * y;
  return {p, sign(std::fma(x, y, -p))};  // the function fma is exact by definition
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity