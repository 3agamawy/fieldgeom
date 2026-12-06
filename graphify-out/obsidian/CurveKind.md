---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Expected Edge Data"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# CurveKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::CurveKind` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:48)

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
- [[Line]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Unsupported]] - `case_of` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[is_exact()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[random_case()]] - `references` [EXTRACTED]
- [[to_string()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data