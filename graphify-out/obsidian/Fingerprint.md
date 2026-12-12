---
source_file: "include/fieldgeom/brep/fingerprint.h"
type: "code"
community: "Community 432"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_432
---

# Fingerprint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Fingerprint` · in [[brepfingerprint.h]] · [include/fieldgeom/brep/fingerprint.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/fingerprint.h:20)

```cpp
struct Fingerprint {
  std::string code;  // "FG1-" and 128 bits in hexadecimal. Not complete: "FG1-PART-" and the same
  bool complete = false;  // false: something of the part is not in the equation
  std::string missing;    // what, when it is not complete
  std::string equation;   // the text, with the code in it
  Frame3 frame;           // the part's own frame, in the coordinates of the model
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[brepfingerprint.h]] - `contains` [EXTRACTED]
- [[code_7]] - `defines` [EXTRACTED]
- [[complete_5]] - `defines` [EXTRACTED]
- [[equation]] - `defines` [EXTRACTED]
- [[frame_9]] - `defines` [EXTRACTED]
- [[missing_5]] - `defines` [EXTRACTED]
- [[string_117]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_432