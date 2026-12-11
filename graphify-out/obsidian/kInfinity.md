---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# kInfinity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:54)

```cpp
  // Numbers, not functions of the standard library: a function that is not marked for the GPU is
  // dropped from GPU code without a word when a template calls it, and its branch with it.
  static constexpr R kInfinity = std::numeric_limits<R>::infinity();
```
<!-- context:end -->

## Connections
- [[IntervalMath]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78