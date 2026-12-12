---
source_file: "include/fieldgeom/graph/fingerprint.h"
type: "code"
community: "Community 233"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_233
---

# Fingerprint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Fingerprint` · in [[graphfingerprint.h]] · [include/fieldgeom/graph/fingerprint.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/fingerprint.h:21)

```cpp
struct Fingerprint {
  std::string code;  // "FG1-FIELD-" and 128 bits in hexadecimal. Not complete: "FG1-FIELD-PART-"
  bool complete = false;  // false: something of the part is not in the formula
  std::string missing;    // what, when it is not complete
  // "f(x, y, z) = ..." over several lines, with the names of the pieces after '#'. It has only
  // + - * / ^ min max abs sqrt and numbers. Empty when there is none.
  std::string formula;
  std::string place;  // where a Transform at the root puts the part. Empty: nowhere else
};
```
<!-- context:end -->

## Connections
- [[code_3]] - `defines` [EXTRACTED]
- [[complete_2]] - `defines` [EXTRACTED]
- [[formula_7]] - `defines` [EXTRACTED]
- [[graphfingerprint.h]] - `contains` [EXTRACTED]
- [[missing_2]] - `defines` [EXTRACTED]
- [[place_7]] - `defines` [EXTRACTED]
- [[string_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_233