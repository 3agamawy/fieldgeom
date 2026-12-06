---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# max_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:61)

```cpp
Slot max_of(const Slot& a, const Slot& b) {
  Slot s;
  s.f = max(a.f, b.f);
  s.lower_ok = a.f.lo() > b.f.lo()
                   ? a.lower_ok
                   : (b.f.lo() > a.f.lo() ? b.lower_ok : (a.lower_ok || b.lower_ok));
  s.upper_ok = a.upper_ok && b.upper_ok && s.f.hi() < 0.0;
  s.took_b = b.f.lo() > a.f.hi();
  const Slot& w = s.took_b ? b : a;
  s.winner = w.winner;
  s.flipped = w.flipped;
  return s;
}
```
<!-- context:end -->

## Connections
- [[Slot_1]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers