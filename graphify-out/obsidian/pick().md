---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# pick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:45)

```cpp
double pick(std::mt19937_64& rng, const Interval& a) {
  switch (rng() % 4) {
    case 0:
      return a.lo();
    case 1:
      return a.hi();
    default: {
      const double x = a.lo() + (a.hi() - a.lo()) * unit(rng);
      return std::fmin(std::fmax(x, a.lo()), a.hi());
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_6]] - `references` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity