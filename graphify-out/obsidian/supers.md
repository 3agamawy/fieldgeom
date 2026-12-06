---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# supers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.h]] · [src/step/schema.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:51)

```cpp
  Role role = Role::Known;  // Known, Deferred or Unsupported
  std::string_view label;   // for Deferred and Unsupported: what it is, in words
  std::vector<Ent> supers;
```
<!-- context:end -->

## Connections
- [[EntityInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan