---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .mul()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::mul` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:68)

```cpp
  static FG_IM B mul(const B& a, const B& b) {
    return {least(mul_down(a.lo, b.lo), mul_down(a.lo, b.hi), mul_down(a.hi, b.lo),
                  mul_down(a.hi, b.hi)),
            most(mul_up(a.lo, b.lo), mul_up(a.lo, b.hi), mul_up(a.hi, b.lo), mul_up(a.hi, b.hi))};
  }
```
<!-- context:end -->

## Connections
- [[dot-least()]] - `calls` [EXTRACTED]
- [[dot-most()]] - `calls` [EXTRACTED]
- [[B_10]] - `references` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[mul_down()]] - `calls` [EXTRACTED]
- [[mul_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78