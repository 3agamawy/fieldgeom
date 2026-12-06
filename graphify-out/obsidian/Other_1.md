---
source_file: "tests/brep_support.h"
type: "code"
community: "Exchange-File Records"
location: "L385"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# other

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:385](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:385)

```cpp
  double distance = std::numeric_limits<double>::infinity();  // to the nearest sample
  std::uint32_t face = brep::kNoIndex;                        // the face it is on
  double other = std::numeric_limits<double>::infinity();     // nearest sample of any other face
```
<!-- context:end -->

## Connections
- [[NearestFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records