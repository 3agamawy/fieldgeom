---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .div()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::div` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:73](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:73)

```cpp
  static FG_IM B div(const B& a, const B& b) {
    if (!(b.lo > R(0) || b.hi < R(0))) {
      return is_valid(a) && is_valid(b) ? entire() : invalid();
    }
    return {least(div_down(a.lo, b.lo), div_down(a.lo, b.hi), div_down(a.hi, b.lo),
                  div_down(a.hi, b.hi)),
            most(div_up(a.lo, b.lo), div_up(a.lo, b.hi), div_up(a.hi, b.lo), div_up(a.hi, b.hi))};
  }
```
<!-- context:end -->

## Connections
- [[dot-entire()_1]] - `calls` [EXTRACTED]
- [[dot-invalid()_1]] - `calls` [EXTRACTED]
- [[dot-is_valid()_2]] - `calls` [EXTRACTED]
- [[dot-least()]] - `calls` [EXTRACTED]
- [[dot-most()]] - `calls` [EXTRACTED]
- [[B_15]] - `references` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[div_down()]] - `calls` [EXTRACTED]
- [[div_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95