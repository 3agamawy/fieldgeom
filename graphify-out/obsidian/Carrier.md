---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 74"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# Carrier

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Carrier` · in [[curves.h]] · [src/boundary/curves.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:30)

```cpp
// A whole, untrimmed surface.
struct Carrier {
  brep::SurfaceKind kind = brep::SurfaceKind::Plane;
  Frame3 f;          // as brep::Surface has it. A cone's radius grows along z
  double r = 0.0;    // cylinder, sphere: the radius. Cone: at the origin. Torus: the tube
  double big = 0.0;  // torus: the radius of the tube's centre circle
  double k = 0.0;    // cone: how much the radius grows per mm along z
};
```
<!-- context:end -->

## Connections
- [[dot-meeting()]] - `references` [EXTRACTED]
- [[dot-side()]] - `references` [EXTRACTED]
- [[Builder_1]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[add()_1]] - `references` [EXTRACTED]
- [[big_3]] - `defines` [EXTRACTED]
- [[common_point()]] - `references` [EXTRACTED]
- [[crossings()_2]] - `references` [EXTRACTED]
- [[curves.h]] - `contains` [EXTRACTED]
- [[f_4]] - `defines` [EXTRACTED]
- [[fit()]] - `references` [EXTRACTED]
- [[follow()_1]] - `references` [EXTRACTED]
- [[followed()]] - `references` [EXTRACTED]
- [[k_6]] - `defines` [EXTRACTED]
- [[kind_29]] - `defines` [EXTRACTED]
- [[meet()_1]] - `references` [EXTRACTED]
- [[normal()]] - `references` [EXTRACTED]
- [[outline()_1]] - `references` [EXTRACTED]
- [[pipe_and_bend()]] - `references` [EXTRACTED]
- [[plane_cylinder()]] - `references` [EXTRACTED]
- [[r_6]] - `defines` [EXTRACTED]
- [[roundness()]] - `references` [EXTRACTED]
- [[same()_2]] - `references` [EXTRACTED]
- [[settle()_2]] - `references` [EXTRACTED]
- [[touching_point()]] - `references` [EXTRACTED]
- [[value()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74