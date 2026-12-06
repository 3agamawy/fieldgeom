---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .offset()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::offset` · in [[schema.h]] · [src/step/schema.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:72)

```cpp
  // Where the own attributes of `owner` begin in a one-name instance of `type`. -1: `owner` is
  // not `type` or one of its supertypes.
  int offset(Ent type, Ent owner) const;
```

Defined at [src/step/schema.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:136):

```cpp
int Schema::offset(Ent type, Ent owner) const {
  for (const auto& [ent, off] : info(type).layout) {
    if (ent == owner) return off;
  }
  return -1;
}
```
<!-- context:end -->

## Connections
- [[Ent]] - `references` [EXTRACTED]
- [[Readerget()]] - `calls` [INFERRED]
- [[Schema]] - `method` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan