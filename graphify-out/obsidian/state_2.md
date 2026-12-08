---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 285"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_285
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::State` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:122](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:122)

```cpp
enum State : std::uint32_t {
  kNothing,  // not even the side is certain
  kSide,     // the side is, and one end of the distance
  kExact     // both ends are, and they are close together
};
```
<!-- context:end -->

## Connections
- [[kExact]] - `case_of` [EXTRACTED]
- [[kNothing_1]] - `case_of` [EXTRACTED]
- [[kSide]] - `case_of` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_285