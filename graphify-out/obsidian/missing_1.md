---
source_file: "include/fieldgeom/brep/fingerprint.h"
type: "code"
community: "Community 321"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_321
---

# missing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.h]] · [include/fieldgeom/brep/fingerprint.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/fingerprint.h:23)

```cpp
  std::string code;  // "FG1-" and 128 bits in hexadecimal. Not complete: "FG1-PART-" and the same
  bool complete = false;  // false: something of the part is not in the equation
  std::string missing;    // what, when it is not complete
```
<!-- context:end -->

## Connections
- [[Fingerprint]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_321