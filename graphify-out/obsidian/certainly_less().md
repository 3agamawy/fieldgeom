---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L181"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# certainly_less()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:181](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:181)

```cpp
// True when every point of a is less than every point of b.
constexpr bool certainly_less(const Interval& a, const Interval& b) { return a.hi() < b.lo(); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry