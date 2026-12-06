---
source_file: "tests/brep_support.h"
type: "code"
community: "Exchange-File Records"
location: "L382"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# NearestFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::NearestFace` · in [[brep_support.h]] · [tests/brep_support.h:382](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:382)

```cpp
struct NearestFace {
  double distance = std::numeric_limits<double>::infinity();  // to the nearest sample
  std::uint32_t face = brep::kNoIndex;                        // the face it is on
  double other = std::numeric_limits<double>::infinity();     // nearest sample of any other face
};
```
<!-- context:end -->

## Connections
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[distance_4]] - `defines` [EXTRACTED]
- [[face_11]] - `defines` [EXTRACTED]
- [[nearest_face()]] - `references` [EXTRACTED]
- [[other_1]] - `defines` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records