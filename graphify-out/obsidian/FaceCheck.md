---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Community 137"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# FaceCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::FaceCheck` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:41)

```cpp
// What was found for one named face.
struct FaceCheck {
  graph::FaceName name;
  graph::Expect expect = graph::Expect::Some;
  bool resolved = false;         // the name leads to a face of a leaf of the shape
  bool checked = false;          // samples were taken and every one had an answer
  std::uint32_t samples = 0;     // points on the face
  std::uint32_t shown = 0;       // of them, on the part and named as this face
  std::uint32_t covered = 0;     // on the part, but another face that lies in the same place wins
  std::uint32_t unknown = 0;     // the field gave no bound there
  std::uint32_t bound_only = 0;  // of shown and covered: answered with a bound only
  std::uint32_t sectors = 0;     // Ring: sectors around the axis that hold a sample
  std::uint32_t sectors_shown = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `references` [EXTRACTED]
- [[Expect]] - `references` [EXTRACTED]
- [[FaceName]] - `references` [EXTRACTED]
- [[Status]] - `references` [EXTRACTED]
- [[bound_only_1]] - `defines` [EXTRACTED]
- [[checked]] - `defines` [EXTRACTED]
- [[covered_1]] - `defines` [EXTRACTED]
- [[expect_2]] - `defines` [EXTRACTED]
- [[featurecheck.h]] - `contains` [EXTRACTED]
- [[finding()]] - `references` [EXTRACTED]
- [[name_13]] - `defines` [EXTRACTED]
- [[resolved_1]] - `defines` [EXTRACTED]
- [[samples_2]] - `defines` [EXTRACTED]
- [[sectors_1]] - `defines` [EXTRACTED]
- [[sectors_shown]] - `defines` [EXTRACTED]
- [[shown_1]] - `defines` [EXTRACTED]
- [[uint32_t_6]] - `references` [EXTRACTED]
- [[unknown_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137