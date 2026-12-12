---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 30"
location: "L27"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_30
---

# .between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Numbers::between` · in [[cut_support.h]] · [tests/cut_support.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:27)

```cpp
  double between(double lo, double hi) {
    return lo + (hi - lo) * (static_cast<double>(next() >> 11) * 0x1.0p-53);
  }
```
<!-- context:end -->

## Connections
- [[dot-in()]] - `calls` [EXTRACTED]
- [[Numbers]] - `method` [EXTRACTED]
- [[TEST()_26]] - `calls` [INFERRED]
- [[random_case()]] - `calls` [INFERRED]
- [[random_direction()_1]] - `calls` [INFERRED]
- [[random_frame()_2]] - `calls` [INFERRED]
- [[random_surface()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_30