---
source_file: "tests/prim_support.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L67"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# width()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:67)

```cpp
inline double width(const Interval& a) { return a.hi() - a.lo(); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Brief_Phases_and_Plan