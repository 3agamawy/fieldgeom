---
source_file: "src/step/schema.h"
type: "code"
community: "Entity Schema Table"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Schema_Table
---

# label

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.h]] · [src/step/schema.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:50)

```cpp
  Role role = Role::Known;  // Known, Deferred or Unsupported
  std::string_view label;   // for Deferred and Unsupported: what it is, in words
```
<!-- context:end -->

## Connections
- [[EntityInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Schema_Table