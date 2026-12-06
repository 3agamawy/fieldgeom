---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Damage Records"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::State` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:30)

```cpp
enum class State : std::uint8_t {
  Ok,          // every rule of its kind was checked and holds
  Changed,     // it is there, but no longer what it was declared as
  Broken,      // a face it needs is not on the part, or a name leads nowhere
  NotChecked,  // nothing wrong was found, but not every rule could be checked
  Waiting,     // its maker is suppressed
  Missing,     // its maker was deleted
};
```
<!-- context:end -->

## Connections
- [[Broken]] - `case_of` [EXTRACTED]
- [[Changed]] - `case_of` [EXTRACTED]
- [[Missing_2]] - `case_of` [EXTRACTED]
- [[NotChecked]] - `case_of` [EXTRACTED]
- [[Ok_1]] - `case_of` [EXTRACTED]
- [[Status]] - `references` [EXTRACTED]
- [[Waiting_2]] - `case_of` [EXTRACTED]
- [[featurecheck.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records