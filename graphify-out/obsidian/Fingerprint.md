---
source_file: "include/fieldgeom/brep/fingerprint.h"
type: "code"
community: "Community 186"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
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
- [[TEST()_9]] - `references` [EXTRACTED]
- [[brepfingerprint.h]] - `contains` [EXTRACTED]
- [[check()_1]] - `references` [EXTRACTED]
- [[code_2]] - `defines` [EXTRACTED]
- [[complete_1]] - `defines` [EXTRACTED]
- [[equation]] - `defines` [EXTRACTED]
- [[equation_text()]] - `references` [EXTRACTED]
- [[frame_2]] - `defines` [EXTRACTED]
- [[missing]] - `defines` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_186