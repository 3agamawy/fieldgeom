---
source_file: "include/fieldgeom/brep/fingerprint.h"
type: "code"
community: "Community 254"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# complete

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.h]] · [include/fieldgeom/brep/fingerprint.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/fingerprint.h:22)

```cpp
  std::string code;  // "FG1-" and 128 bits in hexadecimal. Not complete: "FG1-PART-" and the same
  bool complete = false;  // false: something of the part is not in the equation
```
<!-- context:end -->

## Connections
- [[Fingerprint]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254