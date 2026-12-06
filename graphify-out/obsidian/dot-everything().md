---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Fixture Part Writers"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .everything()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Box3::everything` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:23)

```cpp
  static constexpr Box3 everything() {
    const double inf = std::numeric_limits<double>::infinity();
    return {{-inf, -inf, -inf}, {inf, inf, inf}};
  }
```
<!-- context:end -->

## Connections
- [[dot-negate()]] - `calls` [EXTRACTED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[dot-world_box()]] - `calls` [EXTRACTED]
- [[Box3]] - `method` [EXTRACTED]
- [[bounds()]] - `calls` [EXTRACTED]
- [[box_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers