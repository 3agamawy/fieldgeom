---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 278"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .radius()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Curve::radius` · in [[curves.h]] · [src/boundary/curves.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:63)

```cpp
  Vec3 along(double t) const;  // the derivative
  double speed() const;        // the length of the derivative is at most this
  double radius() const;       // the smallest radius of curvature, roughly
```

Defined at [src/boundary/curves.cpp:609](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:609):

```cpp
double Curve::radius() const {
  if (kind == CurveKind::Line) return kFar;
  return kind == CurveKind::BSpline ? a : std::min(a * a / b, b * b / a);
}
```
<!-- context:end -->

## Connections
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Curve]] - `method` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278