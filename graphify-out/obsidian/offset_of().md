---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# offset_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:83)

```cpp
Slot offset_of(const Slot& a, const Interval& r) {
  Slot s = a;
  s.f = a.f - r;
  s.took_b = false;
  if (r.lo() > 0.0) {
    s.lower_ok = a.lower_ok && s.f.lo() > 0.0;
  } else {
    s.upper_ok = a.upper_ok && s.f.hi() < 0.0;
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers