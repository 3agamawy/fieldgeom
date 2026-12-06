---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Damage Records"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# Broken

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:33)

```cpp
  Ok,          // every rule of its kind was checked and holds
  Changed,     // it is there, but no longer what it was declared as
  Broken,      // a face it needs is not on the part, or a name leads nowhere
```
<!-- context:end -->

## Connections
- [[State]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records