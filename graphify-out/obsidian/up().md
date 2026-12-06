---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:60)

```cpp
inline double up(double x) { return std::nextafter(x, std::numeric_limits<double>::infinity()); }
```
<!-- context:end -->

## Connections
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry