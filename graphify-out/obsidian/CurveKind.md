---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 94"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_94
---

# CurveKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::CurveKind` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:53)

```cpp
// The numbers are part of a solid's content id, so a new kind is added at the end.
enum class CurveKind : std::uint8_t {
  Line = 0,
  Circle = 1,
  Ellipse = 2,      // these three have a closed form
  BSpline = 3,      // evaluated as pieces (brep/bezier.h) when its numbers could be read
  Unsupported = 4,  // anything else, or one of the others with invalid values
  Hyperbola = 5,    // these two are evaluated as one piece each
  Parabola = 6
};
```
<!-- context:end -->

## Connections
- [[BSpline]] - `case_of` [EXTRACTED]
- [[Circle]] - `case_of` [EXTRACTED]
- [[Curve_1]] - `references` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Ellipse]] - `case_of` [EXTRACTED]
- [[Hyperbola]] - `case_of` [EXTRACTED]
- [[Line_8]] - `case_of` [EXTRACTED]
- [[Parabola]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Unsupported_5]] - `case_of` [EXTRACTED]
- [[add_round()]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[has_frame()]] - `references` [EXTRACTED]
- [[is_conic()]] - `references` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[random_case()]] - `references` [EXTRACTED]
- [[to_string()_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_94