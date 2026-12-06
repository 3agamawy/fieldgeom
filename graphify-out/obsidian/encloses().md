---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# encloses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:86)

```cpp
bool encloses(const Interval& r, const Exact& v) {
  const bool above_lo = v.rounded > r.lo() || (v.rounded == r.lo() && v.err_sign >= 0);
  const bool below_hi = v.rounded < r.hi() || (v.rounded == r.hi() && v.err_sign <= 0);
  return above_lo && below_hi;
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity