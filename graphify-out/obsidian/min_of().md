---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# min_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:48)

```cpp
// A later operand wins only when it is certainly smaller (for max: larger). Values that the
// arithmetic cannot tell apart are a tie, and a tie keeps the lower leaf.
Slot min_of(const Slot& a, const Slot& b) {
  Slot s;
  s.f = min(a.f, b.f);
  s.upper_ok = a.f.hi() < b.f.hi()
                   ? a.upper_ok
                   : (b.f.hi() < a.f.hi() ? b.upper_ok : (a.upper_ok || b.upper_ok));
  s.lower_ok = a.lower_ok && b.lower_ok && s.f.lo() > 0.0;
  s.took_b = b.f.hi() < a.f.lo();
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