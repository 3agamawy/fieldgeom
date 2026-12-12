---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::down` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:63)

```cpp
  // The next number toward minus infinity, and toward plus infinity.
  // On the processor only: GPU code asks for the direction of each operation instead.
  static inline R down(R x) { return std::nextafter(x, -kInfinity); }
```
<!-- context:end -->

## Connections
- [[IntervalMath]] - `method` [EXTRACTED]
- [[add_down()]] - `calls` [EXTRACTED]
- [[div_down()]] - `calls` [EXTRACTED]
- [[mul_down()]] - `calls` [EXTRACTED]
- [[sqrt_down()]] - `calls` [EXTRACTED]
- [[sub_down()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95