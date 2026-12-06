---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# exact_sum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:67)

```cpp
Exact exact_sum(double x, double y) {
  const double s = x + y;
  const double bb = s - x;
  const double e = (x - (s - bb)) + (y - bb);  // Knuth's two-sum: s + e is the exact sum
  return {s, sign(e)};
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity