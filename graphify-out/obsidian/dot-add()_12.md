---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::add` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:66)

```cpp
  static FG_IM B add(const B& a, const B& b) { return {add_down(a.lo, b.lo), add_up(a.hi, b.hi)}; }
```
<!-- context:end -->

## Connections
- [[B_16]] - `references` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[add_down()]] - `calls` [EXTRACTED]
- [[add_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78