---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Community 37"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_37
---

# exact_quotient()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:77)

```cpp
Exact exact_quotient(double x, double y) {
  const double q = x / y;
  return {q, sign(std::fma(-q, y, x)) * sign(y)};  // x / y - q = (x - q y) / y
}
```
<!-- context:end -->

## Connections
- [[Exact_1]] - `references` [EXTRACTED]
- [[TEST()_33]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_37