---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# sign_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:36)

```cpp
int sign_of(const Interval& v) { return v.lo() > 0.0 ? 1 : (v.hi() < 0.0 ? -1 : 0); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-solve()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan