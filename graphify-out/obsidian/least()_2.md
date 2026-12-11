---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L444"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:444](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:444)

```cpp
// As min_of in eval/reference.cpp. A tie keeps the earlier shape.
FG_HOT Slot least(const Slot& a, const Slot& b) {
  const std::uint32_t upper = a.hi < b.hi ? a.facts : (b.hi < a.hi ? b.facts : (a.facts | b.facts));
  Slot s;
  s.lo = min_of(a.lo, b.lo);
  s.hi = min_of(a.hi, b.hi);
  s.facts = (upper & kUpper) | (s.lo > 0.0F ? a.facts & b.facts & kLower : 0U);
  s.step = b.lo + b.hi < a.lo + a.hi ? b.step : a.step;
  return s;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Hint]] - `references` [EXTRACTED]
- [[Plain]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[greatest()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163