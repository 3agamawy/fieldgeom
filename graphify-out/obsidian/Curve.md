---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 261"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_261
---

# Curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Curve` · in [[curves.h]] · [src/boundary/curves.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:47)

```cpp
struct Curve {
  brep::CurveKind kind = brep::CurveKind::Line;  // line, circle, ellipse, or B-spline when fitted
  Frame3 f;
  double a = 0.0;
  double b = 0.0;
  double lo = 0.0;  // the stretch of the parameter that matters
  double hi = kTurn;
  bool closed = true;
  // Fitted: cubic Bezier pieces, four points each and the last shared with the next. Piece i runs
  // over the parameters i to i + 1.
  std::vector<Vec3> bezier;
  std::vector<std::uint32_t> on;  // the surfaces that hold the curve

  Vec3 at(double t) const;
  Vec3 along(double t) const;  // the derivative
  double speed() const;        // the length of the derivative is at most this
  double radius() const;       // the smallest radius of curvature, roughly
};
```
<!-- context:end -->

## Connections
- [[dot-along()]] - `method` [EXTRACTED]
- [[dot-at()_1]] - `method` [EXTRACTED]
- [[dot-radius()]] - `method` [EXTRACTED]
- [[dot-speed()]] - `method` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_6]] - `defines` [EXTRACTED]
- [[b_6]] - `defines` [EXTRACTED]
- [[bezier_1]] - `defines` [EXTRACTED]
- [[closed_4]] - `defines` [EXTRACTED]
- [[curves.h]] - `contains` [EXTRACTED]
- [[f_3]] - `defines` [EXTRACTED]
- [[hi_17]] - `defines` [EXTRACTED]
- [[kind_23]] - `defines` [EXTRACTED]
- [[lo_18]] - `defines` [EXTRACTED]
- [[on_3]] - `defines` [EXTRACTED]
- [[uint32_t_57]] - `references` [EXTRACTED]
- [[vector_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_261