---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# one_step_wide()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:94)

```cpp
// One step either side of the rounded result, or the result itself where the operation is exact
// by its nature (adding 0, multiplying by 0, 1 or -1).
bool one_step_wide(const Interval& r, double rounded) {
  return (r.lo() == std::nextafter(rounded, -kInf) && r.hi() == std::nextafter(rounded, kInf)) ||
         (r.lo() == rounded && r.hi() == rounded);
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity