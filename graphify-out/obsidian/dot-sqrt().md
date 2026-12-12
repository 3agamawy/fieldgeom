---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# .sqrt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::sqrt` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:82)

```cpp
  // The square root of the part of the range that is not negative. Invalid if there is none.
  static FG_IM B sqrt(const B& a) {
    if (!(a.hi >= R(0))) {
      return invalid();
    }
    const R lo = a.lo <= R(0) ? R(0) : larger(R(0), sqrt_down(a.lo));
    return {lo, a.hi == R(0) ? R(0) : sqrt_up(a.hi)};
  }
```
<!-- context:end -->

## Connections
- [[dot-invalid()_1]] - `calls` [EXTRACTED]
- [[dot-larger()]] - `calls` [EXTRACTED]
- [[B_16]] - `references` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[sqrt_down()]] - `calls` [EXTRACTED]
- [[sqrt_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78