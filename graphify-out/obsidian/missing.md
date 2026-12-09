---
source_file: "include/fieldgeom/graph/fingerprint.h"
type: "code"
community: "Community 233"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_233
---

# missing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.h]] · [include/fieldgeom/graph/fingerprint.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/fingerprint.h:24)

```cpp
  std::string code;  // "FG1-FIELD-" and 128 bits in hexadecimal. Not complete: "FG1-FIELD-PART-"
  bool complete = false;  // false: something of the part is not in the formula
  std::string missing;    // what, when it is not complete
```
<!-- context:end -->

## Connections
- [[Fingerprint_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_233