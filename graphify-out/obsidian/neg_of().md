---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# neg_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:74)

```cpp
Slot neg_of(const Slot& a) {
  Slot s = a;
  s.f = -a.f;
  s.lower_ok = a.upper_ok;
  s.upper_ok = a.lower_ok;
  s.flipped = !a.flipped;
  s.took_b = false;
  return s;
}
```
<!-- context:end -->

## Connections
- [[Slot_1]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers