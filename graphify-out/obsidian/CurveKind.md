---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Expected Face Loops"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# CurveKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::CurveKind` · in [[model.h]] · [include/fieldgeom/brep/model.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:48)

```cpp
enum class CurveKind : std::uint8_t {
  Line,
  Circle,
  Ellipse,  // exact
  BSpline,  // recognized, read in P5
  Unsupported
};
```
<!-- context:end -->

## Connections
- [[BSpline]] - `case_of` [EXTRACTED]
- [[Circle]] - `case_of` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Ellipse]] - `case_of` [EXTRACTED]
- [[Line_6]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Unsupported_3]] - `case_of` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[random_case()]] - `references` [EXTRACTED]
- [[to_string()_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops