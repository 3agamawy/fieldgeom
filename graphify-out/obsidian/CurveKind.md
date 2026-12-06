---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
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
- [[Line_4]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Unsupported_3]] - `case_of` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[make_stretch()]] - `references` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[random_case()]] - `references` [EXTRACTED]
- [[to_string()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds