---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .sub()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::sub` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:67)

```cpp
  static FG_IM B sub(const B& a, const B& b) { return {sub_down(a.lo, b.hi), sub_up(a.hi, b.lo)}; }
```
<!-- context:end -->

## Connections
- [[B_15]] - `references` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[sub_down()]] - `calls` [EXTRACTED]
- [[sub_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95