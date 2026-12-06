---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# exact_sqrt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:81)

```cpp
Exact exact_sqrt(double x) {
  const double s = std::sqrt(x);
  return {s, sign(std::fma(-s, s, x))};  // sqrt(x) - s has the sign of x - s^2
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity