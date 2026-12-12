---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 299"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:34)

```cpp
constexpr const char* to_string(CurvatureBy by) {
  switch (by) {
    case CurvatureBy::None:
      return "none";
    case CurvatureBy::ClosedForm:
      return "closed form";
    case CurvatureBy::SecondDerivatives:
      return "second derivatives";
    case CurvatureBy::Differences:
      return "differences";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[CurvatureBy]] - `references` [EXTRACTED]
- [[querycurvature.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299