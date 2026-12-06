---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L183"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# possibly_less()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:183](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:183)

```cpp
// True when some point of a is less than some point of b.
constexpr bool possibly_less(const Interval& a, const Interval& b) { return a.lo() < b.hi(); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry