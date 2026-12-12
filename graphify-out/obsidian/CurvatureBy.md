---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 299"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# CurvatureBy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::CurvatureBy` · in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:28)

```cpp
enum class CurvatureBy : std::uint8_t {
  None,               // no answer
  ClosedForm,         // the face's own formula
  SecondDerivatives,  // one evaluation of a freeform face's second derivatives
  Differences         // four evaluations of the one piece's gradient, beside the point
};
```
<!-- context:end -->

## Connections
- [[ClosedForm]] - `case_of` [EXTRACTED]
- [[Curvature]] - `references` [EXTRACTED]
- [[Differences]] - `case_of` [EXTRACTED]
- [[None_4]] - `case_of` [EXTRACTED]
- [[SecondDerivatives]] - `case_of` [EXTRACTED]
- [[querycurvature.h]] - `contains` [EXTRACTED]
- [[to_string()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299