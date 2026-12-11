---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 22"
location: "L48"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_22
---

# .rad()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::rad` · in [[interval.h]] · [include/fieldgeom/core/interval.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:48)

```cpp
  // A radius r with [mid - r, mid + r] containing the interval.
  double rad() const {
    const double m = mid();
    return IntervalMath<double>::up(std::max(m - lo_, hi_ - m));
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_9]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [EXTRACTED]
- [[Interval]] - `method` [EXTRACTED]
- [[agrees_with_its_formula()]] - `calls` [INFERRED]
- [[ask()_3]] - `calls` [INFERRED]
- [[eval()]] - `calls` [INFERRED]
- [[evaluate_with()]] - `calls` [INFERRED]
- [[leaf_eval()]] - `calls` [INFERRED]
- [[leaf_range()]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_22