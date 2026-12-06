---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Damage Records"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# Missing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:36)

```cpp
  NotChecked,  // nothing wrong was found, but not every rule could be checked
  Waiting,     // its maker is suppressed
  Missing,     // its maker was deleted
```
<!-- context:end -->

## Connections
- [[State]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records