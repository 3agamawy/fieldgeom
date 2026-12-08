---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:51)

```cpp
template <class R>
FG_HD R least(R a, R b) {
  return b < a ? b : a;
}
```
<!-- context:end -->

## Connections
- [[dot-operator()()_6]] - `calls` [INFERRED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11