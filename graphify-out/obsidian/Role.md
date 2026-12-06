---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Role

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Role` · in [[schema.h]] · [src/step/schema.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:34)

```cpp
// What the reader does with a type.
enum class Role : std::uint8_t {
  Known,        // read
  Deferred,     // geometry that is read in P5. Today its faces are bound-only
  Unsupported,  // geometry that is not read
  Ignored,      // not geometry: presentation, annotation, administration, property values
  Unknown       // not in the table at all
};
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `references` [EXTRACTED]
- [[Deferred]] - `case_of` [EXTRACTED]
- [[EntityInfo]] - `references` [EXTRACTED]
- [[Ignored]] - `case_of` [EXTRACTED]
- [[Known]] - `case_of` [EXTRACTED]
- [[RawClass]] - `references` [EXTRACTED]
- [[Readerrole()]] - `references` [EXTRACTED]
- [[Unknown]] - `case_of` [EXTRACTED]
- [[Unsupported]] - `case_of` [EXTRACTED]
- [[schema.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan