---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Damage Records"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# NotChecked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:34)

```cpp
  Changed,     // it is there, but no longer what it was declared as
  Broken,      // a face it needs is not on the part, or a name leads nowhere
  NotChecked,  // nothing wrong was found, but not every rule could be checked
```
<!-- context:end -->

## Connections
- [[State]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records